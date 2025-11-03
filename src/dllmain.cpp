#include <Windows.h>

#include "foo_select_dead.h"

void init_console()
{
	AllocConsole();

	freopen("conin$", "r", stdin);
	freopen("conout$", "w", stdout);
	freopen("conout$", "w", stderr);
}

BOOL WINAPI DllMain(HINSTANCE hinstDLL, DWORD fdwReason, LPVOID lpReserved)
{
	if (fdwReason == DLL_PROCESS_ATTACH)
	{
#ifdef _DEBUG
		init_console();
#endif
		init_foo_select_dead();
	}

	if (fdwReason == DLL_PROCESS_DETACH)
	{
	}

	return TRUE;
}
