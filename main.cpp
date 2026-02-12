#include <windows.h>
#include <d3d9.h>
#include <mutex>
#include <toml++/toml.hpp>

#include "nya_dx9_hookbase.h"
#include "nya_commonhooklib.h"
#include "nfsc.h"

#include "include/chloemenulib.h"

void DisableKeyboardInput(bool disable) {
	NyaHooks::InputBlockerHook::bInputsBlocked = disable;
}

void UpdateD3DProperties() {
	g_pd3dDevice = GameD3DDevice;
	ghWnd = GameWindow;
	GetRacingResolution(&nResX, &nResY);
}

const char* versionString = "NFS Carbon Menu Lib 1.00";

#include "menulib.h"

BOOL WINAPI DllMain(HINSTANCE, DWORD fdwReason, LPVOID) {
	switch( fdwReason ) {
		case DLL_PROCESS_ATTACH: {
			if (NyaHookLib::GetEntryPoint() != 0x47E926) {
				MessageBoxA(nullptr, "Unsupported game version! Make sure you're using v1.3 (.exe size of 6029312 bytes)", "nya?!~", MB_ICONERROR);
				return TRUE;
			}

			if (!InitAndLoadConfig("NFSCMenuLib_gcp.toml")) return TRUE;
			
			NyaHooks::PlaceD3DHooks();
			NyaHooks::D3DEndSceneHook::aFunctions.push_back(D3DHookMain);
			NyaHooks::D3DResetHook::aFunctions.push_back(OnD3DReset);
			NyaHooks::WndProcHook::Init();
			NyaHooks::WndProcHook::aFunctions.push_back(WndProcHook);
			NyaHooks::InputBlockerHook::Init();
		} break;
		default:
			break;
	}
	return TRUE;
}