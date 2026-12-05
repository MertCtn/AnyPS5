#include "SceTypes.hpp"
#include "prx/libScePad/include/Pad.hpp"
#include "prx/libScePad/include/PadState.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

constexpr int alreadyOpened = static_cast<int>(0x80920004);

void Require(bool value) {
    if (!value) {
        std::fprintf(stderr, "check failed\n");
        std::exit(1);
    }
}

bool IsStandardHandle(int handle) {
    return handle >= PAD_HANDLE_BASE && handle < PAD_HANDLE_BASE + PAD_MAX_CONTROLLERS;
}

} // namespace

int main() {
    Require(scePadClose_nid_postfix(1) == PAD_ERROR_INVALID_HANDLE);
    Require(scePadDeviceOpen(1, PAD_PORT_TYPE_STANDARD, 0) == PAD_ERROR_NOT_INITIALIZED);
    Require(scePadInit_nid_postfix() == PAD_OK);
    std::vector<int> handles;
    for (std::uint64_t device = 1; device <= 24; ++device) {
        const int handle = scePadDeviceOpen(device, PAD_PORT_TYPE_STANDARD, 0);
        Require(handle >= 0x100 && !IsStandardHandle(handle));
        for (const int open : handles) Require(open != handle);
        handles.push_back(handle);
    }
    Require(scePadDeviceOpen(25, PAD_PORT_TYPE_STANDARD, 0) == alreadyOpened);
    Require(scePadClose_nid_postfix(handles[0]) == PAD_OK);
    Require(scePadClose_nid_postfix(handles[0]) == PAD_ERROR_INVALID_HANDLE);
    const int reopened = scePadDeviceOpen(25, PAD_PORT_TYPE_STANDARD, 0);
    Require(reopened >= 0x100);
    for (const int open : handles) Require(open != reopened);
    Require(scePadClose_nid_postfix(0x1234) == PAD_ERROR_INVALID_HANDLE);
    for (const int open : handles) {
        if (open == handles[0]) continue;
        Require(scePadClose_nid_postfix(open) == PAD_OK);
    }
    Require(scePadClose_nid_postfix(reopened) == PAD_OK);
}
