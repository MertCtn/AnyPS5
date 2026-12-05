# libScePad

## change [scePadOpenExt2, scePadDeviceOpen, scePadGetDataInternal]

- [scePadOpenExt2, scePadGetDataInternal](../../../core/libs/prx/libScePad/Export.cpp) (libScePad) - argument registers recovered (a `uint8_t`-port internal read into `PadData`). The internal read's behaviour for a withdrawn pad is unknown; shadPS4 stubs both as empty. Both still throw.

## add Unknown function info

- [scePadDeviceOpen](../../../core/libs/prx/libScePad/Export.cpp) (libScePad) - follows firmware 12.70 `libScePad.sprx` disassembly (not a console): without initialization returns `0x80920005`, claims the first of 24 device slots under a lock with the handle word as the used flag, returns `0x80920004` when none is free, then assigns an emulated driver handle instead of the `0x800C4802` ioctl (no pad driver on the host) and registers it with `sceMbusAddHandleByDeviceId(0, handle, deviceId, index, type, 0)`; success returns the handle. `scePadClose` scans the same table, frees the slot and calls `sceMbusRemoveHandle(0, handle)` with the emulated `0x80084803` release. Closes when: measured on a console.

# libSceMbus

## change [sceMbusAddHandleByDeviceId]

- [sceMbusAddHandleByDeviceId](../../../core/libs/prx/libSceMbus/Export.cpp) (libSceMbus) - the six-argument ABI is confirmed, including the 64-bit device ID; the pad open path passes class 0 with its index and type. The host keeps the registration in a table and returns 0; service-side failures and unknown-class answers are unmeasured.

## change [sceMbus control and handle registration]

- [sceMbus control and handle registration](../../../core/libs/prx/libSceMbus/PendingExports.cpp): argument positions and transmitted widths are recovered for control acquisition, process attachment and user binding. `sceMbusAddHandleByDeviceId` and `sceMbusRemoveHandle` moved to `Export.cpp` with host-side bookkeeping that returns 0. Several scalar field meanings still depend on the service protocol; the 64-bit control value and unnamed registration fields must not be interpreted as pointers. AcquireControlList returns a constant error without reading its incoming arguments, so its source signature remains unresolved.
