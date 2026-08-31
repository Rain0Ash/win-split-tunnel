#pragma once

//
// IOCTLs for controlling the driver.
//

#define ST_DEVICE_TYPE 0x8000

//
// IOCTL_ST_INITIALIZE:
//
// Initialize driver subsystems.
// Input: ST_SUBLAYER_GUIDS containing baseline and DNS sublayer GUIDs.
//
#define IOCTL_ST_INITIALIZE \
	CTL_CODE(ST_DEVICE_TYPE, 1, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_DEQUEUE_EVENT \
	CTL_CODE(ST_DEVICE_TYPE, 2, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_REGISTER_PROCESSES \
	CTL_CODE(ST_DEVICE_TYPE, 3, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_REGISTER_IP_ADDRESSES \
	CTL_CODE(ST_DEVICE_TYPE, 4, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_GET_IP_ADDRESSES \
	CTL_CODE(ST_DEVICE_TYPE, 5, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_SET_CONFIGURATION \
	CTL_CODE(ST_DEVICE_TYPE, 6, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_GET_CONFIGURATION \
	CTL_CODE(ST_DEVICE_TYPE, 7, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_CLEAR_CONFIGURATION \
	CTL_CODE(ST_DEVICE_TYPE, 8, METHOD_NEITHER, FILE_ANY_ACCESS)

#define IOCTL_ST_GET_STATE \
	CTL_CODE(ST_DEVICE_TYPE, 9, METHOD_BUFFERED, FILE_ANY_ACCESS)

#define IOCTL_ST_QUERY_PROCESS \
	CTL_CODE(ST_DEVICE_TYPE, 10, METHOD_BUFFERED, FILE_ANY_ACCESS)

//
// IOCTL_ST_RESET:
//
// Use before attempting to unload the driver.
// Subsystems will be torn down, resources released etc.
//
// On success, the new state will be ST_DRIVER_STATE_STARTED.
// On error, the new state will be ST_DRIVER_STATE_ZOMBIE.
//
#define IOCTL_ST_RESET \
	CTL_CODE(ST_DEVICE_TYPE, 11, METHOD_NEITHER, FILE_ANY_ACCESS)

//
// IOCTL_ST_GET_BUILD_INFO:
//
// Return immutable build and ABI identity. Valid in every driver state.
// Output: ST_BUILD_INFO.
//
#define IOCTL_ST_GET_BUILD_INFO \
	CTL_CODE(ST_DEVICE_TYPE, 12, METHOD_BUFFERED, FILE_ANY_ACCESS)

//
// ST_DRIVER_VERSION_PACKED:
//
// Packed driver version, currently 1.3.0.0.
//
#define ST_DRIVER_VERSION_PACKED 0x01030000UL

//
// ST_DRIVER_BUILD_ID:
//
// Reserved for future use (e.g. build stamping). Always zero today.
//
#define ST_DRIVER_BUILD_ID \
	{ 0x00000000, 0x0000, 0x0000, { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 } }

typedef struct tag_ST_BUILD_INFO
{
	ULONG Size;
	ULONG DriverVersion;
	ULONG InitializeIoctl;
	ULONG Reserved;
	GUID BuildId;
}
ST_BUILD_INFO;

#ifdef __cplusplus
static_assert(sizeof(ST_BUILD_INFO) == 32, "ST_BUILD_INFO ABI size changed");
#endif
