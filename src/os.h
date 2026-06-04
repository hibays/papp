#include "pybind11/pybind11.h" // IWYU pragma: keep
namespace py = pybind11;

#include <filesystem>

#include <windows.h>

typedef std::filesystem::path Path;

// Init os
inline int init_os() {
	auto m = py::module_::import("os");
	if (m.is_none()) {
		py::eval("raise ImportError('os module not found')");
		return 1;
	}

	m.attr("curdir") = py::str(std::filesystem::current_path().string());

	m.def("getenv", [](const char *name) {
		auto size = GetEnvironmentVariable(name, nullptr, 0);
		if (size == 0)
			py::eval("raise KeyError('Given name not found.')");

		std::vector<char> buffer(size);
		GetEnvironmentVariable(name, buffer.data(), size);

		return py::str(buffer.data(), size - 1);
	});

	auto os_path = m.def_submodule("path");

	os_path.def("dirname", [](const char *path) {
		auto parent = Path(path).parent_path().string();
		return py::str(parent);
	});

	os_path.def("join", [](const char *path, py::args args) {
		auto parent = Path(path);
		for (auto &&arg : args) {
			parent.append(arg.cast<std::string>());
		}
		return py::str(parent.string());
	});

	return 0;
}