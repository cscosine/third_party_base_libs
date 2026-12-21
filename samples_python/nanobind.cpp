// nanobind: a C++ function and a class called from Python.

#include <nanobind/nanobind.h>
#include <nanobind/stl/string.h>

#include <iostream>
#include <string>
#include <utility>

namespace {

class Camera {
public:
  explicit Camera(std::string name) : m_name(std::move(name)) {}
  [[nodiscard]] const std::string &name() const { return m_name; }

private:
  std::string m_name;
};

int add(int a, int b) { return a + b; }

constexpr const char *kScript = R"(
import sample
assert sample.add(2, b=3) == 5
assert sample.Camera("left").name == "left"
try:
    sample.add("two", 3)
except TypeError:
    pass
else:
    raise AssertionError("a text taken for a number")
print("called from Python", __import__("sys").version.split()[0], flush=True)
)";

} // namespace

NB_MODULE(sample, module) {
  module.def("add", &add, nanobind::arg("a"), nanobind::arg("b"));
  nanobind::class_<Camera>(module, "Camera").def(nanobind::init<std::string>()).def_prop_ro("name", &Camera::name);
}

int main() {
  if (PyImport_AppendInittab("sample", PyInit_sample) != 0) {
    return 1;
  }
  Py_Initialize();
  const bool passed = PyRun_SimpleString(kScript) == 0;
  const bool ended = Py_FinalizeEx() == 0;
  std::cout << (passed && ended ? "nanobind: passed" : "nanobind: FAILED") << '\n';
  return passed && ended ? 0 : 1;
}
