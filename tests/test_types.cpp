#include "types.h"
#include <cassert>
#include <iostream>

int main() {
    using namespace DPI;

    assert(appTypeToString(AppType::YOUTUBE) == "YouTube");
    assert(appTypeToString(AppType::GITHUB) == "GitHub");
    assert(sniToAppType("www.youtube.com") == AppType::YOUTUBE);
    assert(sniToAppType("github.com") == AppType::GITHUB);
    assert(sniToAppType("example.com") == AppType::HTTPS);

    FiveTuple forward{0x01020304, 0x05060708, 50000, 443, 6};
    FiveTuple reverseTuple = forward.reverse();

    assert(forward.canonical() == reverseTuple.canonical());
    assert(forward.canonical().canonical() == forward.canonical());

    std::cout << "All packet-analyzer unit tests passed." << std::endl;
    return 0;
}
