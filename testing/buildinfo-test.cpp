#include <Windows.h>
#include <winioctl.h>

#include "../src/defs/ioctl.h"

#include <cstddef>
#include <cstdlib>
#include <iostream>

namespace
{

void Expect(bool Condition, const char *Description)
{
	if (!Condition)
	{
		std::cerr << "FAILED: " << Description << '\n';
		std::exit(EXIT_FAILURE);
	}
}

} // namespace

int main()
{
	const GUID expectedBuildId = ST_DRIVER_BUILD_ID;

	Expect(IOCTL_ST_GET_BUILD_INFO == 0x80000030UL, "GET_BUILD_INFO IOCTL is stable");
	Expect(sizeof(ST_BUILD_INFO) == 32, "build info ABI is 32 bytes");
	Expect(offsetof(ST_BUILD_INFO, BuildId) == 16, "build ID offset is stable");
	Expect(ST_DRIVER_VERSION_PACKED == 0x01030000UL, "driver version is 1.3.0.0");
	Expect(IOCTL_ST_INITIALIZE == 0x80000004UL, "initialize IOCTL matches the 1.3 ABI");
	Expect(expectedBuildId.Data1 == 0, "build ID is reserved and zero");
	Expect(expectedBuildId.Data2 == 0, "build ID is reserved and zero");
	Expect(expectedBuildId.Data3 == 0, "build ID is reserved and zero");

	for (size_t index = 0; index < 8; ++index)
	{
		Expect(expectedBuildId.Data4[index] == 0, "build ID is reserved and zero");
	}

	std::cout << "All build-info contract tests passed\n";
	return EXIT_SUCCESS;
}
