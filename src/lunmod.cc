#include "pybind11/pybind11.h" // IWYU pragma: keep
namespace py = pybind11;

#include <windows.h>
#include <winnt.h>

#include <filesystem>
#include <format>

#include "utils.h"

// Init pocketpy runtime
PYBIND11_EMBEDDED_MODULE(launcher, m) {
	m.attr("__exec_path__") = py::str(program_location().string());
	m.attr("__launcher_dir__") = py::str(program_location().parent_path().string());
	m.attr("__runtime_dir__") = py::str(program_location().parent_path().append("runtime").string());

	m.def("create_directories", [](const char *dir) {
		auto code = std::filesystem::create_directories(dir);
		return py::bool_(code);
	});

	m.def("create_directory_symlink", [](const char *target, const char *link) {
		std::error_code ec;
		std::filesystem::create_directory_symlink(target, link, ec);
		return ec.value();
	});

	m.def("make_junction", [](const char *target, const char *junction) {
		unsigned int ec;
		if (CreateSymbolicLink(junction, target, SYMBOLIC_LINK_FLAG_DIRECTORY)) {
			ec = 0;
		} else {
			ec = GetLastError();
		}
		return ec;
	});

	m.def("is_junction", [](const char *path) {
		DWORD attrs = GetFileAttributesA(path);

		// 检查是否是目录类型的重新解析点
		if (attrs == INVALID_FILE_ATTRIBUTES || !(attrs & FILE_ATTRIBUTE_DIRECTORY) ||
			!(attrs & FILE_ATTRIBUTE_REPARSE_POINT)) {
			return false;
		}

		// 打开文件获取重新解析点标签
		HANDLE hFile = CreateFileA(path,
								   0, // 不需要访问权限
								   FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
								   FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);

		if (hFile == INVALID_HANDLE_VALUE) {
			return false;
		}

		BYTE buffer[sizeof(REPARSE_GUID_DATA_BUFFER) + MAXIMUM_REPARSE_DATA_BUFFER_SIZE];
		auto *reparseData = (REPARSE_GUID_DATA_BUFFER *)buffer;
		DWORD bytesReturned;

		bool isJunction = false;
		if (DeviceIoControl(hFile, FSCTL_GET_REPARSE_POINT, nullptr, 0, reparseData, sizeof(buffer), &bytesReturned,
							nullptr)) {
			isJunction = (reparseData->ReparseTag == IO_REPARSE_TAG_MOUNT_POINT);
		}

		CloseHandle(hFile);
		return isJunction;
	});

	m.def("setenv", [](const char *name, const char *value) {
		auto code = SetEnvironmentVariable(name, value);
		return code;
	});

	m.def("stimu_pipe_run", [](const char *app_abs_path, const char *app_args) {
		// track use CreateProcess (argv[0] = app_args[0], not app_abs_path)
		std::string result;

		std::string extpath = app_abs_path;
		if (!std::filesystem::is_regular_file(extpath)) {
			for (auto suf : {".exe", ".com", ".bat", ".cmd"}) {
				if (std::filesystem::is_regular_file(extpath + suf))
					extpath += suf;
			}
		}

		SECURITY_ATTRIBUTES sa;
		HANDLE hRead, hWrite;
		sa.nLength = sizeof(SECURITY_ATTRIBUTES);
		sa.lpSecurityDescriptor = nullptr;
		sa.bInheritHandle = TRUE; // 使子进程继承此句柄

		if (!CreatePipe(&hRead, &hWrite, &sa, 0)) { // 创建匿名管道
			py::eval(std::format("raise RuntimeError('Creating pipe failed: {} {}')", app_abs_path, app_args));
		}

		STARTUPINFO si;
		PROCESS_INFORMATION pi;

		memset(&si, 0, sizeof(si));
		si.cb = sizeof(si);
		si.dwFlags = STARTF_USESTDHANDLES; // 使用标准输入输出句柄，并隐藏窗口
		si.wShowWindow = SW_HIDE;
		si.hStdOutput = hWrite; // 将标准输出重定向到管道写端
		si.hStdError = hWrite;	// 将标准错误重定向到管道写端

		// 启动子进程
		if (!CreateProcess(extpath.c_str(), (char *)app_args, nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si,
						   &pi)) {
			CloseHandle(hWrite);
			CloseHandle(hRead);
			py::eval(std::format("raise RuntimeError('Executing command failed: {} {}')", app_abs_path, app_args));
		}

		CloseHandle(hWrite);

		for (DWORD dwBytesRead = 0;;) {
			char tmp[257] = {0}; // 用于存储命令行输出
			if (!ReadFile(hRead, tmp, 256, &dwBytesRead, nullptr) || !dwBytesRead) {
				CloseHandle(hRead);
				break;
			}
			result += tmp;
		}

		// 终止子进程
		CloseHandle(pi.hThread);
		TerminateProcess(pi.hProcess, 0);
		CloseHandle(pi.hProcess);

		return py::str(result);
	});

	m.def(
		"shell_exec",
		[](const char *cmd, const bool runas) {
			SHELLEXECUTEINFO sei = {sizeof(SHELLEXECUTEINFO)};
			if (runas)
				sei.lpVerb = "runas";
			sei.lpFile = cmd;
			sei.nShow = SW_SHOWNORMAL; // without this,the windows will be hiden
			if (!ShellExecuteEx(&sei)) {
				DWORD dwStatus = GetLastError();
				if (dwStatus == ERROR_CANCELLED) {
					puts("RunAS rejected by user.");
					return py::bool_(false);
				}
				if (dwStatus == ERROR_FILE_NOT_FOUND) {
					return py::bool_(false);
				}
			}

			return py::bool_(true);
		},
		py::arg("cmd"), py::arg("runas") = py::bool_(false));

	m.def("msgbox", [](const char *title, const char *text) {
		auto code = MessageBox(nullptr, text, title, MB_OK);

		return code;
	});
}