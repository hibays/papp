#include "pybind11/pybind11.h" // IWYU pragma: keep
namespace py = pybind11;

#include <windows.h>
#include <winnt.h>

#include "MinHook.h"

#include "utils.h"

#include <pthread.h>

// Init pocketpy runtime
PYBIND11_EMBEDDED_MODULE(path, m) {
	m.def("msgbox", [](const char *title, const char *text) {
		auto code = MessageBox(NULL, text, title, MB_OK);

		return code;
	});
}
