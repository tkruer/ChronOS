#include <chronos/chronos.hpp>
#include <iostream>

int main() {
  std::cout << "ChronOS demo boot\n";
  chronos::kernel k{};
  k.boot();
  return 0;
}
