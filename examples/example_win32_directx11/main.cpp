#define IMGUI_DEFINE_MATH_OPERATORS
#include "main.h"
#include <Windows.h>
#include <winternl.h>
#include "aimbot.h"
#include "gui.h"
#include "cheat.h"
#include "memory.h"
#include "memory_ext.h"
#include "driver_interface.h"

static auto last_color_change = std::chrono::steady_clock::now();
static int auto_color_index = 0;
static int color_change_speed = 500; // Default 500ms
static bool LineRunning = true;
static bool DotRunning = false;
static bool TriangleRunning = false;
static bool checkbox[99] = {false};

// static bool SpeedEnable;
static bool camraEnable;
static bool lindingEnable;
static bool wallEnable;
static bool wallbetaEnable;

// Key Binds
static int aimbot_aikey;
static int aim_headkey;
static int aim_dragkey;
static int fakelag_key;
static int streamer_modekey;
static int camrakey;
static int lindinkey;
static int speedkey;
static int wallkey;
static int wallbetakey;
static int flykey;
static int flyrunkey;
static int x2key;
static int aimbotheadxkey;
static int backjumpkey;

int entityspeed = 0;
int entityspeed1 = 0;

std::atomic<bool> stopThread(false);
std::thread scopeThread;

HANDLE ProcessHandle;
std::string MemoryLogs;

Memory memory;
AimbotMemory mm;
AimbotAI ai;
SmartyMemory mirza;
SmartyMemory Smarty2;
CheatManager fastshadow;

using namespace KeyAuth;

std::string name = skCrypt("InsaneCheats").decrypt();
std::string ownerid = skCrypt("sQ7PEXqCUh").decrypt();
std::string secret =
    skCrypt("7c4e666f9be869f69c7d8683630cb9b7616785b1b45f09ee146cdd017b3680d9")
        .decrypt();
std::string version = skCrypt("1.0").decrypt();
std::string url = skCrypt("https://keyauth.win/api/1.2/").decrypt();

api KeyAuthApp(name, ownerid, secret, version, url);

namespace texture {
ID3D11ShaderResourceView *logo = nullptr;
}

static float fakelag2 = 2.0f;

bool isProcessFrozen = false;

bool hotkeypressed1 = false;
bool hotkeypressed2 = false;
bool hotkeypressed3 = false;
float rafax[10] = {0.0f};

int entitycamerarsave = 0;
int entitycamerar = 0;
int entityspeedsave = 0;
int entityfastlandsave = 0;
int entityfastland = 0;
int entityWallHacksave = 0;
int entityWallHack = 0;
int entityCameraHack = 0;
int streamermode = 0;
int pintop = 0;
bool run;
bool walll;

static int fl = 0;

namespace var {
int slider_integer = 250;
float slider_float = 50.f;
bool run;
bool camra;
bool wall;
bool head;
bool drag;
bool landing;
bool sped;
bool fly;
bool walll;
bool x2;
bool x4;
bool fix;
bool aimbothead;
bool switchawm;
bool amoawm;
bool awm3d;
bool aimbotheadxx;
bool reset;
bool jump;

} // namespace var

struct c_bytes {
  std::vector<DWORD_PTR> camra;
  std::vector<DWORD_PTR> SniperFastSwitch;
  std::vector<DWORD_PTR> x2;
  std::vector<DWORD_PTR> x4;
  std::vector<DWORD_PTR> walll;
  std::vector<DWORD_PTR> fs;
  std::vector<DWORD_PTR> hd;
  std::vector<DWORD_PTR> linding;
  std::vector<DWORD_PTR> sped;
  std::vector<DWORD_PTR> fov;
  std::vector<DWORD_PTR> glitchfire;
  std::vector<DWORD_PTR> fly;
  std::vector<DWORD_PTR> reset;
  std::vector<DWORD_PTR> sniperswitch;
  std::vector<DWORD_PTR> m82b;
  std::vector<DWORD_PTR> bytesawm;
  std::vector<DWORD_PTR> wall;
  std::vector<DWORD_PTR> amoloca;
  std::vector<DWORD_PTR> run;
  std::vector<DWORD_PTR> fix;
  std::vector<DWORD_PTR> switchawm;
  std::vector<DWORD_PTR> amoawm;
  std::vector<DWORD_PTR> awm3d;
  std::vector<DWORD_PTR> jump;
};
c_bytes bytes;

namespace esp {
bool money = true;
bool nickname = true;
bool weapon = true;
bool zoom = true;

bool c4 = true;
bool HP_line = true;
bool hit = true;
bool box = true;
bool bomb = true;

static float box_color[4] = {37 / 255.f, 37 / 255.f, 47 / 255.f, 1.f};
static float nick_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float money_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float zoom_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float c4_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float bomb_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float hp_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float hp_line_color[4] = {112 / 255.f, 109 / 255.f, 214 / 255.f, 1.f};
static float weapon_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};
static float hit_color[4] = {255 / 255.f, 255 / 255.f, 255 / 255.f, 1.f};

int hp = 85;
} // namespace esp

int page = 0;

static float tab_alpha = 0.f; /* */
static float tab_add;         /* */
static int active_tab = 0;

std::string btn_txt = "Login";

DWORD picker_flags =
    ImGuiColorEditFlags_NoSidePreview | ImGuiColorEditFlags_AlphaBar |
    ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_AlphaPreview;
bool beginmark = true;
bool RGBBB = true;
bool done = false;
bool fake_lag;
bool show_menu = true;
static bool streammode = false;

bool initialized = false;
bool initialized2 = false;
bool authed = false;

int Getid(const char *procnname) {

  if (procnname == NULL)
    return 0;
  DWORD pid = 0;
  DWORD threadCount = 0;

  HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
  PROCESSENTRY32 pe;

  pe.dwSize = sizeof(PROCESSENTRY32);
  Process32First(hSnap, &pe);
  while (Process32Next(hSnap, &pe)) {
    if (_tcsicmp(pe.szExeFile, procnname) == 0) {
      if ((int)pe.cntThreads > threadCount) {
        threadCount = pe.cntThreads;

        pid = pe.th32ProcessID;
      }
    }
  }
  return pid;
}

void aimhead() {

  notificationSystem.AddNotification("Notification", "Aimbot Head Activating!",
                                     ImGui::GetColorU32(c::accent));

  std::vector<DWORD_PTR> addressScan;
  std::vector<BYTE> scanAimbot = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA5, 0x43, '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', '?', 0x80, 0xBF }; // AOB aqui

  if (mirza.AttackProcess("HD-Player.exe")) {
  }

  SYSTEM_INFO si;
  GetSystemInfo(&si);

  DWORD_PTR startAddress = (DWORD_PTR)si.lpMinimumApplicationAddress;
  DWORD_PTR endAddress = (DWORD_PTR)si.lpMaximumApplicationAddress;

  addressScan.clear();

  mirza.FindPattern(startAddress, endAddress, scanAimbot.data(), addressScan);

  if (addressScan.empty()) {
    Beep(1000, 900);
    notificationSystem.AddNotification("Notification",
                                       "Aimbot Head Not Activated",
                                       ImGui::GetColorU32(c::accent));
  } else {
    // Definir mapas para valores originales
    std::map<DWORD_PTR, int> originalValues;
    std::map<DWORD_PTR, int> originalValues2;

    for (auto currentAddress : addressScan) {
      DWORD_PTR Nestax = 0xAF; // Put Your Read Offset Here
      DWORD_PTR xNesta = 0xAB; // Put Your Write Offset Here

      DWORD_PTR addressToSave = currentAddress + Nestax;
      DWORD_PTR addressToSave9 = currentAddress + xNesta;

      int buffer = 0;
      int buffer9 = 0;

      // Leer memoria y guardar valores originales
      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave, &buffer,
                        sizeof(buffer), nullptr);
      originalValues[addressToSave] = buffer;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave9, &buffer9,
                        sizeof(buffer9), nullptr);
      originalValues[addressToSave9] = buffer9;

      DWORD_PTR headBytes = currentAddress + xNesta;
      DWORD_PTR chestBytes = currentAddress + Nestax;

      int ValorCabeça = 0;
      int ChestValor = 0;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)headBytes, &ValorCabeça,
                        sizeof(ValorCabeça), nullptr);
      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)chestBytes, &ChestValor,
                        sizeof(ChestValor), nullptr);

      WriteProcessMemory(mirza.ProcessHandle, (LPVOID)chestBytes, &ValorCabeça,
                         sizeof(ValorCabeça), nullptr);
      WriteProcessMemory(mirza.ProcessHandle, (LPVOID)headBytes, &ChestValor,
                         sizeof(ChestValor), nullptr);

      int buffer1 = 0;
      int buffer19 = 0;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave, &buffer1,
                        sizeof(buffer1), nullptr);
      originalValues2[addressToSave] = buffer1;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave9, &buffer19,
                        sizeof(buffer19), nullptr);
      originalValues2[addressToSave9] = buffer19;
    }

    sndPlaySound("C:\\Windows\\Aimbot Activated.wav", SND_ASYNC | SND_FILENAME);
  }

  CloseHandle(mirza.ProcessHandle);
  notificationSystem.AddNotification("Notification", "Aimbot Head Activated",
                                     ImGui::GetColorU32(c::accent));
}

void aimdrag() {

  notificationSystem.AddNotification("Notification", "Aimbot Drag Activating!",
                                     ImGui::GetColorU32(c::accent));

  std::vector<DWORD_PTR> addressScan;
  std::vector<BYTE> scanAimbot = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF,
      0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0xA5, 0x43, '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',  '?',
      '?',  '?',  '?',  '?',  '?',  0x80, 0xBF}; // AOB aqui

  if (mirza.AttackProcess("HD-Player.exe")) {
  }

  SYSTEM_INFO si;
  GetSystemInfo(&si);

  DWORD_PTR startAddress = (DWORD_PTR)si.lpMinimumApplicationAddress;
  DWORD_PTR endAddress = (DWORD_PTR)si.lpMaximumApplicationAddress;

  addressScan.clear();

  mirza.FindPattern(startAddress, endAddress, scanAimbot.data(), addressScan);

  if (addressScan.empty()) {
    Beep(1000, 900);
    notificationSystem.AddNotification("Notification",
                                       "Aimbot Drag Not Activated",
                                       ImGui::GetColorU32(c::accent));
  } else {
    // Definir mapas para valores originales
    std::map<DWORD_PTR, int> originalValues;
    std::map<DWORD_PTR, int> originalValues2;

    for (auto currentAddress : addressScan) {
      DWORD_PTR Nestax = 0xEB; // Put Your Read Offset Here
      DWORD_PTR xNesta = 0xAB; // Put Your Write Offset Here

      DWORD_PTR addressToSave = currentAddress + Nestax;
      DWORD_PTR addressToSave9 = currentAddress + xNesta;

      int buffer = 0;
      int buffer9 = 0;

      // Leer memoria y guardar valores originales
      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave, &buffer,
                        sizeof(buffer), nullptr);
      originalValues[addressToSave] = buffer;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave9, &buffer9,
                        sizeof(buffer9), nullptr);
      originalValues[addressToSave9] = buffer9;

      DWORD_PTR headBytes = currentAddress + xNesta;
      DWORD_PTR chestBytes = currentAddress + Nestax;

      int ValorCabeça = 0;
      int ChestValor = 0;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)headBytes, &ValorCabeça,
                        sizeof(ValorCabeça), nullptr);
      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)chestBytes, &ChestValor,
                        sizeof(ChestValor), nullptr);

      WriteProcessMemory(mirza.ProcessHandle, (LPVOID)chestBytes, &ValorCabeça,
                         sizeof(ValorCabeça), nullptr);
      WriteProcessMemory(mirza.ProcessHandle, (LPVOID)headBytes, &ChestValor,
                         sizeof(ChestValor), nullptr);

      int buffer1 = 0;
      int buffer19 = 0;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave, &buffer1,
                        sizeof(buffer1), nullptr);
      originalValues2[addressToSave] = buffer1;

      ReadProcessMemory(mirza.ProcessHandle, (LPCVOID)addressToSave9, &buffer19,
                        sizeof(buffer19), nullptr);
      originalValues2[addressToSave9] = buffer19;
    }

    sndPlaySound("C:\\Windows\\Aimbot Activated.wav", SND_ASYNC | SND_FILENAME);
  }

  CloseHandle(mirza.ProcessHandle);
  notificationSystem.AddNotification("Notification", "Aimbot Drag Activated",
                                     ImGui::GetColorU32(c::accent));
}

////Sniper Scope SAFE

//// CAMERA LEFT SAFE

void camraxxx() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0x7F, 0x00,
      0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0xFF};
  std::vector<BYTE> Replacesniperscope1 = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x63, 0x40, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0x7F, 0x00,
      0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0xFF};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::camra) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.camra);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.camra);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

// WALLHACK SAFE

void wallhack() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x3F, 0xAE, 0x47, 0x81, 0x3F, 0xAE, 0x47, 0x81, 0x3F, 0xAE, 0x47, 0x81,
      0x3F, 0x00, 0x1A, 0xB7, 0xEE, 0xDC, 0x3A, 0x9F, 0xED, 0x30, 0x00, 0x4F,
      0xE2, 0x43, 0x2A, 0xB0, 0xEE, 0xEF, 0x0A, 0x60, 0xF4, 0x43, 0x6A, 0xF0,
      0xEE, 0x1C, 0x00, 0x8A, 0xE2, 0x43, 0x5A, 0xF0, 0xEE, 0x8F, 0x0A, 0x48,
      0xF4, 0x43, 0x2A, 0xF0, 0xEE, 0x43, 0x7A, 0xB0, 0xEE, 0x8F, 0x0A, 0x40,
      0xF4, 0x41, 0xAA, 0xB0, 0xEE, 0xFE, 0x05, 0xA0, 0xE3, 0x41, 0x1A, 0xF0,
      0xEE, 0x2C, 0x00, 0x8A, 0xE5, 0x10};
  std::vector<BYTE> Replacesniperscope1 = {
      0x3F, 0xAE, 0x47, 0x81, 0x3F, 0xAE, 0x47, 0x81, 0xBF, 0xAE, 0x47, 0x81,
      0x3F, 0xAE, 0x1A, 0xB7, 0xEE, 0xDC, 0x3A, 0x9F, 0xED, 0x30, 0x00, 0x4F,
      0xE2, 0x43, 0x2A, 0xB0, 0xEE, 0xEF, 0x0A, 0x60, 0xF4, 0x43, 0x6A, 0xF0,
      0xEE, 0x1C, 0x00, 0x8A, 0xE2, 0x43, 0x5A, 0xF0, 0xEE, 0x8F, 0x0A, 0x48,
      0xF4, 0x43, 0x2A, 0xF0, 0xEE, 0x43, 0x7A, 0xB0, 0xEE, 0x8F, 0x0A, 0x40,
      0xF4, 0x41, 0xAA, 0xB0, 0xEE, 0xFE, 0x05, 0xA0, 0xE3, 0x41, 0x1A, 0xF0,
      0xEE, 0x2C, 0x00, 0x8A, 0xE5, 0x10};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::wall) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.walll);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.walll);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

// WALL HACK FULL BYPASS

void wallhackbypass() {
  std::vector<BYTE> Searchsniperscope1 = {0x00, 0xA0, 0xE1, 0x18, 0x10, 0x8D,
                                          0xE5, 0x1C, 0x10, 0x8D, 0xE5, 0x10,
                                          0x17, 0x02, 0xE3, 0x34};
  std::vector<BYTE> Replacesniperscope1 = {0x00, 0xA0, 0xE1, 0x18, 0x10, 0x8D,
                                           0xE5, 0x1C, 0x10, 0x8D, 0xE5, 0x10,
                                           0x17, 0x02, 0xE3, 0x00};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::wall) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.wall);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.wall);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

// FASTLINDING SAFE

void landingx() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0x7F, 0x00,
      0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0xFF};
  std::vector<BYTE> Replacesniperscope1 = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x80, 0x7F, 0x00,
      0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0x7F, 0x00, 0x00, 0x80, 0xFF};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::landing) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.linding);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.linding);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

// SPEED SAFE

void SpeedHack() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x02, 0x2B, 0x07, 0x3D, 0x02, 0x2B, 0x07, 0x3D, 0x02, 0x2B,
      0x07, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x9B, 0x6C, 0xF2, 0x41};
  std::vector<BYTE> Replacesniperscope1 = {
      0xE3, 0xA5, 0x9B, 0x3C, 0xE3, 0xA5, 0x9B, 0x3C, 0x02, 0x2B,
      0x07, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x9B, 0x6C, 0xF2, 0x41};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::sped) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.sped);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.sped);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

//// SCOPE X2

void SCOPE2X() {
  std::vector<BYTE> Searchsniperscope1 = {
      0xC0, 0x3F, 0x33, 0x33, 0x93, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x02, 0x00, 0x00, 0x00, 0xEC, 0x51, 0xB8, 0x3D,
      0xCD, 0xCC, 0x4C, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0,
      0x42, 0x00, 0x00, 0xC0, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xF0, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x01};
  std::vector<BYTE> Replacesniperscope1 = {
      0xC0, 0x3F, 0x33, 0x33, 0x93, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x3F, 0x00, 0x00, 0x00, 0xEC, 0x51, 0xB8, 0x3D,
      0xCD, 0xCC, 0x4C, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA0,
      0x42, 0x00, 0x00, 0xC0, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xF0, 0x3F, 0x00, 0x00, 0x80, 0x5C, 0x01};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::x2) {
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Searchsniperscope1.data(),
                                         Replacesniperscope1.data(), bytes.x2);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.x2);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

//// SCOPE X4

void SCOPE4X() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x20, 0x40, 0xCD, 0xCC, 0x8C, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x04, 0x00, 0x00, 0x00, 0x29, 0x5C, 0x8F, 0x3D,
      0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0xF0, 0x41, 0x00, 0x00, 0x48,
      0x42, 0x00, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xD0, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x01};
  std::vector<BYTE> Replacesniperscope1 = {
      0x20, 0x40, 0xCD, 0xCC, 0x8C, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x3F, 0x00, 0x00, 0x00, 0x29, 0x5C, 0x8F, 0x3D,
      0x00, 0x00, 0x00, 0x3F, 0x00, 0x00, 0xF0, 0x41, 0x00, 0x00, 0x48,
      0x42, 0x00, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xD0, 0x3F, 0x00, 0x00, 0x80, 0x5C, 0x01};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::x4) {
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Searchsniperscope1.data(),
                                         Replacesniperscope1.data(), bytes.x4);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.x4);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

//// BACK JUMP

void jump() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF};
  std::vector<BYTE> Replacesniperscope1 = {
      0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x80, 0xBF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xBF};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::jump) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.jump);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.jump);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

//// FIX DAMAGE

void Dmgfix() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x6D, 0x00, 0x00, 0x00, 0xF2, 0xA9, 0x06, 0x06, 0xD3, 0x72, 0x17, 0x06,
      0x41, 0x23, 0x05, 0x06, 0x45, 0x23, 0x05, 0x06, 0x47, 0x23, 0x05, 0x06,
      0x48, 0x23, 0x05, 0x06, 0x49, 0x23, 0x05, 0x06, 0x4A, 0x23, 0x05, 0x06,
      0x4C, 0x23, 0x05, 0x06, 0x4D, 0x23, 0x05, 0x06, 0x4E, 0x23, 0x05, 0x06,
      0x50, 0x23, 0x05, 0x06, 0x51, 0x23, 0x05, 0x06, 0x52, 0x23, 0x05, 0x06,
      0x53, 0x23, 0x05, 0x06, 0x54, 0x23, 0x05, 0x06, 0x55, 0x23, 0x05, 0x06,
      0x56, 0x23, 0x05, 0x06, 0x58, 0x23, 0x05, 0x06, 0x59, 0x23, 0x05, 0x06,
      0x5A, 0x23, 0x05, 0x06, 0x5B, 0x23, 0x05, 0x06, 0x5C, 0x23, 0x05, 0x06,
      0x84, 0x65, 0x14, 0x06, 0x86, 0x65, 0x14, 0x06, 0x87, 0x65, 0x14, 0x06,
      0x88, 0x65, 0x14, 0x06, 0x89, 0x65, 0x14, 0x06, 0x8A, 0x65, 0x14, 0x06,
      0x8B, 0x65, 0x14, 0x06, 0x8D, 0x65, 0x14, 0x06, 0x8E, 0x65, 0x14, 0x06,
      0x91, 0x65, 0x14, 0x06, 0x92, 0x65, 0x14, 0x06, 0x93, 0x65, 0x14, 0x06,
      0x95, 0x65, 0x14, 0x06, 0x96, 0x65, 0x14, 0x06, 0x97, 0x65, 0x14, 0x06,
      0x98, 0x65, 0x14, 0x06, 0x99, 0x65, 0x14, 0x06, 0x9A, 0x65, 0x14, 0x06,
      0x9C, 0x65, 0x14, 0x06, 0x9D, 0x65, 0x14, 0x06, 0x9E, 0x65, 0x14, 0x06,
      0x9F, 0x65, 0x14, 0x06, 0xA0, 0x65, 0x14, 0x06, 0xA1, 0x65, 0x14, 0x06,
      0xA2, 0x65, 0x14, 0x06, 0xA3, 0x65, 0x14, 0x06, 0xA4, 0x65, 0x14, 0x06,
      0xA5, 0x65, 0x14, 0x06, 0xA6, 0x65, 0x14, 0x06, 0xA7, 0x65, 0x14, 0x06,
      0xA8, 0x65, 0x14, 0x06, 0xC2, 0xA7, 0x23, 0x06, 0xC3, 0xA7, 0x23, 0x06,
      0xC4, 0xA7, 0x23, 0x06, 0xA9, 0x65, 0x14, 0x06, 0xAC, 0x65, 0x14, 0x06,
      0xAD, 0x65, 0x14, 0x06, 0xAE, 0x65, 0x14, 0x06, 0x78, 0xB3, 0x12, 0x06,
      0x7F, 0x65, 0x14, 0x06, 0x71, 0x23, 0x05, 0x06, 0x72, 0x23, 0x05, 0x06,
      0xB3, 0x65, 0x14, 0x06, 0x46, 0x23, 0x05, 0x06, 0x4F, 0x23, 0x05, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x9B, 0x65, 0x14, 0x06, 0x4B, 0x23, 0x05, 0x06,
      0x57, 0x23, 0x05, 0x06, 0x8C, 0x65, 0x14, 0x06, 0x94, 0x65, 0x14, 0x06,
      0x8F, 0x65, 0x14, 0x06, 0xAB, 0x65, 0x14, 0x06, 0x90, 0x65, 0x14, 0x06};
  std::vector<BYTE> Replacesniperscope1 = {
      0x6D, 0x00, 0x00, 0x00, 0xF2, 0xA9, 0x06, 0x06, 0xD3, 0x72, 0x17, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x84, 0x65, 0x14, 0x06, 0x86, 0x65, 0x14, 0x06, 0x87, 0x65, 0x14, 0x06,
      0x88, 0x65, 0x14, 0x06, 0x89, 0x65, 0x14, 0x06, 0x8A, 0x65, 0x14, 0x06,
      0x8B, 0x65, 0x14, 0x06, 0x8D, 0x65, 0x14, 0x06, 0x8E, 0x65, 0x14, 0x06,
      0x91, 0x65, 0x14, 0x06, 0x92, 0x65, 0x14, 0x06, 0x93, 0x65, 0x14, 0x06,
      0x95, 0x65, 0x14, 0x06, 0x96, 0x65, 0x14, 0x06, 0x97, 0x65, 0x14, 0x06,
      0x98, 0x65, 0x14, 0x06, 0x99, 0x65, 0x14, 0x06, 0x9A, 0x65, 0x14, 0x06,
      0x9C, 0x65, 0x14, 0x06, 0x9D, 0x65, 0x14, 0x06, 0x9E, 0x65, 0x14, 0x06,
      0x9F, 0x65, 0x14, 0x06, 0xA0, 0x65, 0x14, 0x06, 0xA1, 0x65, 0x14, 0x06,
      0xA2, 0x65, 0x14, 0x06, 0xA3, 0x65, 0x14, 0x06, 0xA4, 0x65, 0x14, 0x06,
      0xA5, 0x65, 0x14, 0x06, 0xA6, 0x65, 0x14, 0x06, 0xA7, 0x65, 0x14, 0x06,
      0xA8, 0x65, 0x14, 0x06, 0xC2, 0xA7, 0x23, 0x06, 0xC3, 0xA7, 0x23, 0x06,
      0xC4, 0xA7, 0x23, 0x06, 0xA9, 0x65, 0x14, 0x06, 0xAC, 0x65, 0x14, 0x06,
      0xAD, 0x65, 0x14, 0x06, 0xAE, 0x65, 0x14, 0x06, 0x78, 0xB3, 0x12, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x72, 0x23, 0x05, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06, 0x85, 0x65, 0x14, 0x06,
      0x57, 0x65, 0x14, 0x06, 0x8C, 0x65, 0x14, 0x06, 0x8F, 0x65, 0x14, 0x06,
      0x8F, 0x65, 0x14, 0x06, 0xAB, 0x65, 0x14, 0x06, 0xAA, 0x65, 0x14, 0x06};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::fix) {
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Searchsniperscope1.data(),
                                         Replacesniperscope1.data(), bytes.fix);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(0x0L, 0x00007fffffffffff,
                                         Replacesniperscope1.data(),
                                         Searchsniperscope1.data(), bytes.fix);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

void SniperSwitch() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x3F, 0x00, 0x00, 0x80, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0x34,
      0x42, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F};
  std::vector<BYTE> Replacesniperscope1 = {
      0x1A, 0x00, 0x00, 0x80, 0x1A, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0x34,
      0x42, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::switchawm) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.switchawm);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.switchawm);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

void amolocation() {
  std::vector<BYTE> Searchsniperscope1 = {
      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x8E, 0x03, 0x00, 0xEE, 0x90, 0x03,
      0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x60, 0x40, 0xCD, 0xCC, 0x8C, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x41, 0x00, 0x00, 0x48,
      0x42, 0x00, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xB0, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x01};
  std::vector<BYTE> Replacesniperscope1 = {
      0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x8E, 0x03, 0x00, 0xEE, 0x90, 0x03,
      0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x60, 0x40, 0xCD, 0xCC, 0x8C, 0x3F, 0x8F, 0xC2, 0xF5, 0x3C, 0xCD,
      0xCC, 0xCC, 0x3D, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x41,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x48,
      0x42, 0x00, 0x00, 0x00, 0x3F, 0x33, 0x33, 0x13, 0x40, 0x00, 0x00,
      0xB0, 0x3F, 0x00, 0x00, 0x80, 0x3F, 0x01};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::amoawm) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.amoawm);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.amoawm);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

void AWMLOCATION() {
  std::vector<BYTE> Searchsniperscope1 = {
      0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F};
  std::vector<BYTE> Replacesniperscope1 = {
      0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x80, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3F};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::awm3d) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.awm3d);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.awm3d);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

void RESETGUEST() {
  std::vector<BYTE> Searchsniperscope1 = {0x10, 0x4C, 0x2D, 0xE9, 0x08, 0xB0,
                                          0x8D, 0xE2, 0x0C, 0x01, 0x9F, 0xE5,
                                          0x00, 0x00, 0x8F, 0xE0};
  std::vector<BYTE> Replacesniperscope1 = {0x01, 0x00, 0xA0, 0xE3, 0x1E, 0xFF,
                                           0x2F, 0xE1, 0x0C, 0x01, 0x9F, 0xE5,
                                           0x00, 0x00, 0x8F, 0xE0};

  // notificationSystem.Notification("Notification", "Applying !", main_color);

  if (var::reset) {
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Searchsniperscope1.data(),
        Replacesniperscope1.data(), bytes.reset);
    if (status)
      notificationSystem.AddNotification("Notification", "Activated !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
    Activado();

  } else {
    desactivar();
    bool status = fastshadow.HookPattern(
        0x0L, 0x00007fffffffffff, Replacesniperscope1.data(),
        Searchsniperscope1.data(), bytes.reset);
    if (status)
      notificationSystem.AddNotification("Notification", "Disactiva !",
                                         ImGui::GetColorU32(c::accent));
    else
      notificationSystem.AddNotification("Notification", "Failed applied!",
                                         ImGui::GetColorU32(c::accent));
  }
}

int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                      LPSTR lpCmdLine, int nCmdShow) {

  KeyAuthApp.init();
  WNDCLASSEXW wc;
  wc.cbSize = sizeof(WNDCLASSEXW);
  wc.style = CS_CLASSDC;
  wc.lpfnWndProc = WndProc;
  wc.cbClsExtra = NULL;
  wc.cbWndExtra = NULL;
  wc.hInstance = nullptr;
  wc.hIcon = nullptr;
  wc.hCursor = LoadCursor(0, IDC_ARROW);
  wc.hbrBackground = nullptr;
  wc.lpszMenuName = L"INSANE CHEATS";
  wc.lpszClassName = L"INSANE CHEATS";
  wc.hIconSm = nullptr;

  RegisterClassExW(&wc);
  hwnd = CreateWindowExW(
      NULL, wc.lpszClassName, L"INSANE CHEATS", WS_POPUP,
      (GetSystemMetrics(SM_CXSCREEN) / 2) - (c::background::size.x / 2),
      (GetSystemMetrics(SM_CYSCREEN) / 2) - (c::background::size.y / 2),
      c::background::size.x, c::background::size.y, 0, 0, 0, 0);

  SetWindowLongA(hwnd, GWL_EXSTYLE,
                 GetWindowLong(hwnd, GWL_EXSTYLE) | WS_EX_LAYERED);

  MARGINS margins = {-1};
  DwmExtendFrameIntoClientArea(hwnd, &margins);

  // Create rounded window region to match the UI rounded corners
  // CreateRoundRectRgn parameters: left, top, right, bottom, width of ellipse,
  // height of ellipse
  int cornerRadius = (int)(c::background::rounding * 2 + 2);
  HRGN hRgn = CreateRoundRectRgn(0, 0, (int)c::background::size.x + 1,
                                 (int)c::background::size.y + 1, cornerRadius,
                                 cornerRadius);
  SetWindowRgn(hwnd, hRgn, TRUE);

  POINT mouse;
  rc = {0};
  GetWindowRect(hwnd, &rc);

  // Initialize Direct3D
  if (!CreateDeviceD3D(hwnd)) {
    CleanupDeviceD3D();
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 1;
  }

  ::ShowWindow(hwnd, SW_SHOWDEFAULT);
  ::UpdateWindow(hwnd);
  bool isClickable = true;
  ToggleClickability(isClickable);
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

  ImFontConfig cfg;
  cfg.FontBuilderFlags = ImGuiFreeTypeBuilderFlags_ForceAutoHint |
                         ImGuiFreeTypeBuilderFlags_LightHinting |
                         ImGuiFreeTypeBuilderFlags_LoadColor;

  io.Fonts->AddFontFromMemoryTTF(&PoppinsRegular, sizeof PoppinsRegular, 20,
                                 NULL, io.Fonts->GetGlyphRangesCyrillic());

  font::primary_font =
      io.Fonts->AddFontFromMemoryTTF(&PoppinsRegular, sizeof PoppinsRegular, 20,
                                     NULL, io.Fonts->GetGlyphRangesCyrillic());

  font::second_font = io.Fonts->AddFontFromMemoryTTF(
      &PoppinsRegular, sizeof(PoppinsRegular), 18, NULL,
      io.Fonts->GetGlyphRangesCyrillic());

  font::icon_font =
      io.Fonts->AddFontFromMemoryTTF(&ico_moon, sizeof(ico_moon), 20, NULL,
                                     io.Fonts->GetGlyphRangesCyrillic());

  font::lexend_general_bold =
      io.Fonts->AddFontFromMemoryTTF(lexend_bold, sizeof(lexend_bold), 18.f,
                                     &cfg, io.Fonts->GetGlyphRangesCyrillic());
  font::lexend_general_bold2 =
      io.Fonts->AddFontFromMemoryTTF(lexend_bold2, sizeof(lexend_bold2), 30.f,
                                     &cfg, io.Fonts->GetGlyphRangesCyrillic());
  font::lexend_bold = io.Fonts->AddFontFromMemoryTTF(
      lexend_regular, sizeof(lexend_regular), 17.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  font::lexend_regular = io.Fonts->AddFontFromMemoryTTF(
      lexend_regular, sizeof(lexend_regular), 14.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  font::icomoon = io.Fonts->AddFontFromMemoryTTF(
      icomoon, sizeof(icomoon), 20.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
  font::DARK = io.Fonts->AddFontFromMemoryTTF(
      DARK, sizeof(DARK), 20.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());

  font::Nevan = io.Fonts->AddFontFromMemoryTTF(
      Nevan, sizeof(Nevan), 20.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
  font::ContiB = io.Fonts->AddFontFromMemoryTTF(
      continuum_bold, sizeof(continuum_bold), 32.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  font::ContiM = io.Fonts->AddFontFromMemoryTTF(
      continuum_medium, sizeof(continuum_medium), 45.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  ImFont *ContiM2 = io.Fonts->AddFontFromMemoryTTF(
      continuum_medium, sizeof(continuum_medium), 32.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  font::tab_font = io.Fonts->AddFontFromMemoryTTF(
      continuum_medium, sizeof(continuum_medium), 18.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());

  font::icomoon_widget = io.Fonts->AddFontFromMemoryTTF(
      icomoon_widget, sizeof(icomoon_widget), 15.f, &cfg,
      io.Fonts->GetGlyphRangesCyrillic());
  font::icomoon_widget2 = io.Fonts->AddFontFromMemoryTTF(
      icomoon, sizeof(icomoon), 16.f, &cfg, io.Fonts->GetGlyphRangesCyrillic());
  font::icon_font2 = io.Fonts->AddFontFromMemoryTTF(
      &icomoon2, sizeof icomoon2, 35, NULL, io.Fonts->GetGlyphRangesCyrillic());

  D3DX11_IMAGE_LOAD_INFO info;
  ID3DX11ThreadPump *pump{nullptr};
  if (texture::logo == nullptr)
    D3DX11CreateShaderResourceViewFromMemory(g_pd3dDevice, logo, sizeof(logo),
                                             &info, pump, &texture::logo, 0);

  ImGui_ImplWin32_Init(hwnd);
  ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

  int cx = GetSystemMetrics(SM_CXSCREEN) / 2;
  int cy = GetSystemMetrics(SM_CYSCREEN) / 2;

  while (!done) {

    MSG msg;
    while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
      ::TranslateMessage(&msg);
      ::DispatchMessage(&msg);
      if (msg.message == WM_QUIT)
        done = true;
    }
    if (done)
      break;

    if (g_ResizeWidth != 0 && g_ResizeHeight != 0) {
      CleanupRenderTarget();
      g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight,
                                  DXGI_FORMAT_UNKNOWN, 0);
      g_ResizeWidth = g_ResizeHeight = 0;
      CreateRenderTarget();
    }

    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();

    static int opacity = 255;
    static bool hide = true;

    if (GetAsyncKeyState(VK_F2) & 1) {
      isClickable = !isClickable;
      hide = !hide;
      ToggleClickability(isClickable);
    }

    if (GetAsyncKeyState(streamer_modekey) & 1) {
      streammode = !streammode;

      HWND hwnd = GetActiveWindow();

      if (streammode) {
        notificationSystem.AddNotification("Done", "Stream Mode Enabled!",
                                           ImGui::GetColorU32(c::accent));

        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);

        ITaskbarList *pTaskList = nullptr;
        CoInitialize(nullptr);
        if (SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr,
                                       CLSCTX_INPROC_SERVER, IID_ITaskbarList,
                                       (LPVOID *)&pTaskList))) {
          pTaskList->DeleteTab(hwnd);
          pTaskList->Release();
        }
        CoUninitialize();
      } else {
        notificationSystem.AddNotification("Done", "Stream Mode Disabled!",
                                           ImGui::GetColorU32(c::accent));

        SetWindowDisplayAffinity(hwnd, WDA_NONE);

        ITaskbarList *pTaskList = nullptr;
        CoInitialize(nullptr);
        if (SUCCEEDED(CoCreateInstance(CLSID_TaskbarList, nullptr,
                                       CLSCTX_INPROC_SERVER, IID_ITaskbarList,
                                       (LPVOID *)&pTaskList))) {
          pTaskList->AddTab(hwnd);
          pTaskList->Release();
        }
        CoUninitialize();
      }
    }

    opacity = ImLerp(opacity, opacity <= 255 && hide ? 300 : 0,
                     ImGui::GetIO().DeltaTime * 8.f);
    if (opacity > 255)
      opacity = 255;
    SetLayeredWindowAttributes(hwnd, RGB(0, 0, 0), opacity, LWA_ALPHA);

    if (GetAsyncKeyState(VK_DELETE) & 1) {
      exit(0);
    }

    static bool isKeyPressed = false;

    if ((GetAsyncKeyState(fakelag_key) & 0x8000) && fakelag2 > 0) {
      if (!isKeyPressed && fake_lag) {
        isKeyPressed = true;
        std::thread([] {
          Beep(444, 500);
          auto start = std::chrono::steady_clock::now();

          PauseNetwork();

          auto elapsed = std::chrono::steady_clock::now() - start;
          auto delay = ToMilliseconds(fakelag2);

          auto remaining =
              delay -
              std::chrono::duration_cast<std::chrono::milliseconds>(elapsed);

          if (remaining.count() > 0)
            std::this_thread::sleep_for(remaining);

          ResumeNetwork();
          Beep(666, 470);
        }).detach();
      }
    } else
      isKeyPressed = false;

    ImGui::NewFrame();
    {

      ImGuiStyle *style = &ImGui::GetStyle();

      style->WindowPadding = ImVec2(0, 0);
      style->ItemSpacing = ImVec2(10, 10);
      style->WindowBorderSize = 0;
      style->ScrollbarSize = 8.f;

      static float color[4] = {

          255, 0, 0, 100

          // R
          // G
          // B
          // A
      };
      // Blue accent
      c::accent = {color[0], color[1], color[2], 1.f};

      // ====== LOGIN SCREEN (UI LIKE NINJA HEX) ======
      if (authed == false) {
        if (!initialized) {
          SetWindowPos(hwnd, nullptr,
                       (GetSystemMetrics(SM_CXSCREEN) / 2) -
                           (c::background::size2.x / 2),
                       (GetSystemMetrics(SM_CYSCREEN) / 2) -
                           (c::background::size2.y / 2),
                       (int)c::background::size2.x, (int)c::background::size2.y,
                       SWP_NOZORDER | SWP_SHOWWINDOW);

          int cornerRadius = (int)(c::background::rounding * 2 + 2);
          HRGN hRgn = CreateRoundRectRgn(0, 0, (int)c::background::size2.x + 1,
                                         (int)c::background::size2.y + 1,
                                         cornerRadius, cornerRadius);
          SetWindowRgn(hwnd, hRgn, TRUE);

          initialized = true;
        }

        ImVec2 windowSize = ImGui::GetWindowSize();
        ImVec2 screenSize = ImGui::GetIO().DisplaySize;

        ImVec2 centerPosition = ImVec2((screenSize.x - windowSize.x) * 0.5f,
                                       (screenSize.y - windowSize.y) * 0.5f);
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(c::background::size2);

        ImGui::Begin("Login", nullptr,
                     ImGuiWindowFlags_NoDecoration |
                         ImGuiWindowFlags_NoBringToFrontOnFocus);
        {
          /* LoadCredentials();*/
          ParticlesV();

          static std::vector<std::string> captions = {
              "WELCOME TO INSANE CHEATS", "BEST PANEL IN THE MARKET",
              "100% SAFE PANEL", "DEVELOPED BY INSANE CHEATS</> "};

          static bool login_page = true;
          static float login_page_offset = 0.f;
          static float animation_speed = 0.1f;
          login_page_offset = ImLerp(
              login_page_offset, login_page ? 40.f : -100.f, animation_speed);

          main_window = ImGui::GetCurrentWindow();
          auto draw = ImGui::GetWindowDrawList();
          const auto &pos = ImGui::GetWindowPos();
          ImVec2 sz = c::background::size2;

          ImU32 bgTop = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.09f, 1.00f));
          ImU32 bgBottom =
              ImGui::GetColorU32(ImVec4(0.03f, 0.03f, 0.035f, 1.00f));
          ImU32 glowGrey =
              ImGui::GetColorU32(ImVec4(1.00f, 1.00f, 1.00f, 0.07f));

          draw->AddRectFilledMultiColor(pos, pos + sz, bgTop, bgTop, bgBottom,
                                        bgBottom);

          draw->AddShadowRect(pos + ImVec2(12, 12), pos + sz - ImVec2(12, 12),
                              glowGrey, 80.f, ImVec2(0, 0), 0, 22.f);

          draw->AddRectFilled(pos + ImVec2(10, 10), pos + sz - ImVec2(10, 10),
                              ImGui::GetColorU32(ImVec4(0.f, 0.f, 0.f, 0.35f)),
                              c::background::rounding);

          draw->AddRect(pos + ImVec2(10, 10), pos + sz - ImVec2(10, 10),
                        ImGui::GetColorU32(ImVec4(1.f, 1.f, 1.f, 0.08f)),
                        c::background::rounding, 0, 1.0f);

          ImGui::PushFont(font::Nevan);

          const char *title1 = "CURSED ";
          const char *title2 = "AURA";
          ImVec2 titlesz1 = ImGui::CalcTextSize(title1);
          ImVec2 titlesz2 = ImGui::CalcTextSize(title2);
          float total_width = titlesz1.x + titlesz2.x;

          float header_center_x = (c::background::size2.x) / 2;
          float start_x = header_center_x - total_width / 2;

          draw->AddShadowRect(ImVec2(pos.x + start_x, pos.y + 18),
                              ImVec2(pos.x + start_x + total_width, pos.y + 48),
                              ImGui::GetColorU32(ImVec4(1.f, 1.f, 1.f, 0.10f)),
                              60.0f, ImVec2(0, 0), 0, 12.0f);

          draw->AddText(ImVec2(pos.x + start_x, pos.y + 20),
                        ImGui::GetColorU32(c::white), title1);
          draw->AddText(ImVec2(pos.x + start_x + titlesz1.x, pos.y + 20),
                        ImGui::GetColorU32(c::accent), title2);

          draw->AddLine(ImVec2(pos.x + start_x, pos.y + 54),
                        ImVec2(pos.x + start_x + total_width, pos.y + 54),
                        ImGui::GetColorU32(ImVec4(1.f, 1.f, 1.f, 0.10f)), 1.0f);

          ImGui::PopFont();

          AnimatedCaption(captions, ImVec2(c::background::size2.x / 2, 80));

          float inputs_w = 255.f;
          ImGui::SetCursorPos(
              ImVec2((c::background::size2.x - inputs_w) / 2.f, 130));
          ImGui::BeginChild("Inputs", ImVec2(inputs_w, 210), 0);
          {
            auto draw2 = ImGui::GetWindowDrawList();

            ImVec2 cur1 = ImGui::GetCursorScreenPos();
            ImVec2 box = ImVec2(c::background::size2.x - 80, 40);
            float r = 8.f;

            ImU32 boxFill =
                ImGui::GetColorU32(ImVec4(0.10f, 0.10f, 0.11f, 0.95f));
            ImU32 boxBorder =
                ImGui::GetColorU32(ImVec4(1.00f, 1.00f, 1.00f, 0.08f));

            draw2->AddRectFilled(cur1, cur1 + box, boxFill, r);
            draw2->AddRect(cur1, cur1 + box, boxBorder, r, 0, 1.0f);

            ImVec2 dotPos1 =
                ImVec2(cur1.x + box.x + 18.f, cur1.y + box.y * 0.5f);
            draw2->AddCircleFilled(dotPos1, 5.f,
                                   ImGui::GetColorU32(ImVec4(1, 1, 1, 0.25f)));
            draw2->AddCircle(dotPos1, 7.f,
                             ImGui::GetColorU32(ImVec4(1.f, 1.f, 1.f, 0.12f)),
                             0, 1.f);

            ImGui::InputTextExNew("v", "Username", username, 64, box, 0, 0, 0);

            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);

            ImVec2 cur2 = ImGui::GetCursorScreenPos();

            draw2->AddRectFilled(cur2, cur2 + box, boxFill, r);
            draw2->AddRect(cur2, cur2 + box, boxBorder, r, 0, 1.0f);

            ImVec2 dotPos2 =
                ImVec2(cur2.x + box.x + 18.f, cur2.y + box.y * 0.5f);
            draw2->AddCircleFilled(dotPos2, 5.f,
                                   ImGui::GetColorU32(ImVec4(1, 1, 1, 0.25f)));
            draw2->AddCircle(dotPos2, 7.f,
                             ImGui::GetColorU32(ImVec4(1.f, 1.f, 1.f, 0.12f)),
                             0, 1.f);

            ImGui::InputTextExNew("x", "Password", password, 64, box, 0, 0, 0);

            static bool show_password = false;
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            ImGui::TextUnformatted("Show Password");
            ImGui::SameLine();
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);
            ImGui::Checkbox("##showpw", &show_password);

            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);

            ImVec2 bcur = ImGui::GetCursorScreenPos();
            ImVec2 bsz = ImVec2(255, 40);

            bool hovered = ImGui::IsMouseHoveringRect(bcur, bcur + bsz);

            ImU32 bFill = ImGui::GetColorU32(
                hovered ? ImVec4(0.16f, 0.16f, 0.17f, 1.00f)
                        : ImVec4(0.13f, 0.13f, 0.14f, 1.00f));

            ImU32 bGlow = ImGui::GetColorU32(
                ImVec4(1.f, 1.f, 1.f, hovered ? 0.10f : 0.06f));

            draw2->AddShadowRect(bcur, bcur + bsz, bGlow, hovered ? 45.f : 35.f,
                                 ImVec2(0, 0), 0, 12.f);
            draw2->AddRectFilled(bcur, bcur + bsz, bFill, 10.f);

            if (ImGui::Button(btn_txt.c_str(), bsz)) {
              btn_txt = "Logging in...";

              std::thread([]() {
                if (KeyAuthApp.data.success) {
                  authed = true;
                  btn_txt = "Login";
                } else {
                  authed = false;
                  btn_txt = "Login";
                }
              }).detach();
            }
          }
          ImGui::EndChild();

          ImGui::SetCursorPos(ImVec2(c::background::size2.x / 2 - 27,
                                     c::background::size2.y - 50));

          if (ImGui::TextButton("C", ImVec2(35, 35), 0))
            ;
          if (ImGui::IsItemClicked())
            ShellExecute(NULL, "open", "https://discord.gg/kS44ghZbBk", NULL,
                         NULL, SW_SHOW);

          move_window2();

          ImGui::End();

          RenderBlur(hwnd);
        }
      }

      if (authed == true) {
        // Resize window to prevent RenderBlur Glitches
        if (!initialized2) {
          SetWindowPos(
              hwnd, nullptr,
              (GetSystemMetrics(SM_CXSCREEN) / 2) - (c::background::size.x / 2),
              (GetSystemMetrics(SM_CYSCREEN) / 2) - (c::background::size.y / 2),
              (int)c::background::size.x, (int)c::background::size.y,
              SWP_NOZORDER | SWP_SHOWWINDOW);
          // Update window region for main menu screen
          int cornerRadius = (int)(c::background::rounding * 2 + 2);
          HRGN hRgn = CreateRoundRectRgn(0, 0, (int)c::background::size.x + 1,
                                         (int)c::background::size.y + 1,
                                         cornerRadius, cornerRadius);
          SetWindowRgn(hwnd, hRgn, TRUE);
          initialized2 = true;
        }

        ImGui::SetNextWindowSize(c::background::size);

        ImGui::SetNextWindowPos(ImVec2(0, 0));

        ImGui::Begin("Menu", nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoDecoration |
                         ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoTitleBar |
                         ImGuiWindowFlags_NoBackground |
                         ImGuiWindowFlags_NoBringToFrontOnFocus |
                         ImGuiWindowFlags_NoScrollWithMouse);
        {

          // ParticlesV(); PARTICLE BAKCHODI

          if (LineRunning) {
            LineRunning = true;
            dot_draw();
            //  DrawBubblesParticles();
            DrawMouseDot();

          } else {
            LineRunning = false;
            dot_destroy();
            DrawMouseDot();

            //  DrawBubblesParticles();
          }
          if (DotRunning) {
            DotRunning = true;
            ParticlesV();
            DrawMouseDot();

            //  DrawBubblesParticles();

          } else {
            DotRunning = false;
            Destroy_ParticlesV();
            DrawMouseDot();

            // DrawBubblesParticles();
          }

          const ImVec2 &pos = ImGui::GetWindowPos();
          const ImVec2 &region = ImGui::GetContentRegionMax();
          const ImVec2 &spacing = style->ItemSpacing;

          main_window = ImGui::GetCurrentWindow();
          auto draw = ImGui::GetWindowDrawList();
          const auto &p = ImGui::GetWindowPos();

          ImGui::GetBackgroundDrawList()->AddRectFilled(
              pos, pos + c::background::size,
              ImGui::GetColorU32(c::background::filling, 0.9f),
              c::background::rounding);

          ImGui::GetBackgroundDrawList()->AddRect(
              pos, pos + c::background::size,
              ImGui::GetColorU32(c::background::stroke),
              c::background::rounding);

          ImGui::GetForegroundDrawList()->AddShadowCircle(
              ImVec2(30, -120), 180.f,
              ImColor(c::accent.x, c::accent.y, c::accent.z, 0.8f), 400.f,
              ImVec2(0, 0), 0, 30);

          ImGui::CustomButton(1, texture::logo, ImVec2(60, 60), ImVec2(0, 0),
                              ImVec2(1, 1), ImGui::GetColorU32(c::accent));

          ImGui::PushFont(font::lexend_bold);

          ImGui::PopFont();

          // Title Stuff - INSANE CHEATS style (ARMORA External inspired)
          ImGui::PushFont(font::Nevan);

          const char *title1 = "INSANE ";
          const char *title2 = "CHEATS";
          ImVec2 titlesz1 = ImGui::CalcTextSize(title1);
          ImVec2 titlesz2 = ImGui::CalcTextSize(title2);
          float total_width = titlesz1.x + titlesz2.x;

          // Center title in the header area
          float header_center_x = (c::background::size2.x) / 2;
          float start_x = header_center_x - total_width / 2;
          // Add accent glow behind the title
          draw->AddShadowRect(ImVec2(start_x, 20),
                              ImVec2(start_x + total_width, 45),
                              ImGui::GetColorU32(c::accent, 0.45f), 60.0f,
                              ImVec2(0, 0), 0, 10.0f);

          draw->AddText(ImVec2(start_x, 20), ImGui::GetColorU32(c::white),
                        title1);
          draw->AddText(ImVec2(start_x + titlesz1.x, 20),
                        ImGui::GetColorU32(c::accent), title2);

          float titlesz_x = total_width;

          // Dev subtitle line separator (ARMORA style)
          ImGui::PopFont();

          ImGui::PushFont(font::lexend_regular);
          const char *dev_text = "Dev : Mikeyy </>";
          ImVec2 dev_text_sz = ImGui::CalcTextSize(dev_text);
          float dev_x = header_center_x - dev_text_sz.x / 2;
          draw->AddText(ImVec2(dev_x, 46),
                        ImGui::GetColorU32(ImVec4(0.70f, 0.70f, 0.70f, 1.0f)),
                        dev_text);
          ImGui::PopFont();

          // Sidebar - Vertical at left
          float tab_size = 40.f;
          float tab_spacing = 10.f;

          ImGui::SetCursorPos(ImVec2(10, 80));

          ImGui::BeginGroup();

          if (edited::Tab(page == 0, "a", "Aimbot", ImVec2(tab_size, tab_size))) {
              page = 0;
          }

          ImGui::SetCursorPosX(10);

          if (edited::Tab(page == 1, "q", "VISUAL", ImVec2(tab_size, tab_size))) {
              page = 1;
          }

          ImGui::SetCursorPosX(10);

          if (edited::Tab(page == 2, "d", "Key Binds", ImVec2(tab_size, tab_size))) {
              page = 2;
          }


          ImGui::SetCursorPosX(10);

          if (edited::Tab(page == 3, "i", "EXTRA", ImVec2(tab_size, tab_size))) {
              page = 3;
          }



          ImGui::SetCursorPosX(10);

          if (edited::Tab(page == 4, "g", "Settings", ImVec2(tab_size, tab_size))) {
              page = 4;
          }

          ImGui::EndGroup();


          tab_alpha = ImLerp(tab_alpha, (page == active_tab) ? 1.f : 0.f, 15.f * ImGui::GetIO().DeltaTime);
          if (tab_alpha < 0.01f && tab_add < 0.01f) active_tab = page;

          float content_x = 65.f;
          float content_width = c::background::size.x - content_x - 15.f;





          static int KeyClosed = VK_DELETE;
          static int keyPressCount = 0;





          ///////////////Keybinds///////////////



          if (GetAsyncKeyState(aimbotheadxkey) & 1)
          {
              if (entityspeed1 == 0)
              {
                  std::thread([=]()
                      {
                          std::thread(aimhead).detach();

                      }).detach();

                  entityspeed1 = 1;
              }
              else if (entityspeed1 == 1)
              {
                  std::thread([=]()
                      {
                          std::thread(aimhead).detach();

                      }).detach();

                  entityspeed1 = 0;
              }
          }



          if (GetAsyncKeyState(aim_dragkey) & 1)
          {
              if (entityspeed1 == 0)
              {
                  std::thread([=]()
                      {
                          std::thread(aimdrag).detach();

                      }).detach();

                  entityspeed1 = 1;
              }
              else if (entityspeed1 == 1)
              {
                  std::thread([=]()
                      {
                          std::thread(aimdrag).detach();

                      }).detach();

                  entityspeed1 = 0;
              }
          }




          if (GetAsyncKeyState(camrakey) & 1)
          {
              if (!var::camra) // If the camera is off, turn it on
              {
                  var::camra = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(camraxxx).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::camra = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(camraxxx).detach();
                      });
                  taskThread.detach();
              }
          }


          if (GetAsyncKeyState(wallkey) & 1)
          {
              if (!var::walll) // If the camera is off, turn it on
              {
                  var::walll = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(wallhack).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::walll = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(wallhack).detach();
                      });
                  taskThread.detach();
              }
          }

          if (GetAsyncKeyState(wallbetakey) & 1)
          {
              if (!var::wall) // If the camera is off, turn it on
              {
                  var::wall = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(wallhackbypass).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::wall = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(wallhackbypass).detach();
                      });
                  taskThread.detach();
              }
          }



          if (GetAsyncKeyState(speedkey) & 1)
          {
              if (!var::sped) // If the camera is off, turn it on
              {
                  var::sped = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(SpeedHack).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::sped = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(SpeedHack).detach();
                      });
                  taskThread.detach();
              }
          }


          if (GetAsyncKeyState(lindinkey) & 1)
          {
              if (!var::landing) // If the camera is off, turn it on
              {
                  var::landing = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(landingx).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::landing = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(landingx).detach();
                      });
                  taskThread.detach();
              }
          }

          if (GetAsyncKeyState(backjumpkey) & 1)
          {
              if (!var::jump) // If the camera is off, turn it on
              {
                  var::jump = true; // Set the camera state to ON

                  std::thread taskThread([]()
                      {
                          std::thread(jump).detach();
                      });
                  taskThread.detach();
              }
              else // If the camera is on, turn it off
              {
                  var::jump = false; // Set the camera state to OFF

                  std::thread taskThread([]()
                      {
                          std::thread(jump).detach();
                      });
                  taskThread.detach();
              }
          }














          ImGui::SetCursorPos(ImVec2(content_x, 75));

          ImGui::PushStyleVar(ImGuiStyleVar_Alpha, tab_alpha * style->Alpha);
          {

              if (active_tab == 0)
              {

                  edited::BeginChild("a", "Aimbot Functions", ImVec2((content_width - 10) / 2, c::background::size.y - 110), ImGuiChildFlags_None);
                  {






                      static bool aimbothead = false;
                      if (edited::Checkbox("[+] Aimbot Head", "Apply In Each Game", &aimbothead))
                      {

                          if (!var::head)
                          {
                              var::head = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(aimhead).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::head = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(aimhead).detach();
                                  });
                              taskThread.detach();
                          }

                      }

                      static bool aimbotdrag = false;
                      if (edited::Checkbox("[+] Aimbot Drag", "Apply In Each Game", &aimbotdrag))
                      {

                          if (!var::drag)
                          {
                              var::drag = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(aimdrag).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::drag = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(aimdrag).detach();
                                  });
                              taskThread.detach();
                          }

                      }




                      static bool aimbot_2xt = false;
                      if (edited::Checkbox("[+] SCOPE X2", "Apply In Each Game", &aimbot_2xt))
                      {

                          if (!var::x2)
                          {
                              var::x2 = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SCOPE2X).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::x2 = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SCOPE2X).detach();
                                  });
                              taskThread.detach();
                          }

                      }

                      static bool aimbot_4xt = false;
                      if (edited::Checkbox("[+] SCOPE X4", "Apply In Each Game", &aimbot_4xt))
                      {

                          if (!var::x4)
                          {
                              var::x4 = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SCOPE4X).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::x4 = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SCOPE4X).detach();
                                  });
                              taskThread.detach();
                          }

                      }




                  }
                  edited::EndChild();

                  ImGui::SameLine(0, 10);
                  ImGui::SetCursorPosY(75);


                  edited::BeginChild("f", "Sniper Functions", ImVec2((content_width - 10) / 2, 190), NULL);
                  {








                      static bool switchawm = false;
                      if (edited::Checkbox("[+] SNIPER SWITCH", "Apply In Each Game", &switchawm)) {

                          if (!var::switchawm)
                          {
                              var::switchawm = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SniperSwitch).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::switchawm = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(SniperSwitch).detach();
                                  });
                              taskThread.detach();
                          }
                      }

                      static bool awmlocation = false;
                      if (edited::Checkbox("[+] SNIPER AIM", "Apply In Each Game", &awmlocation)) {

                          if (!var::awm3d)
                          {
                              var::awm3d = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(AWMLOCATION).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::awm3d = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(AWMLOCATION).detach();
                                  });
                              taskThread.detach();
                          }
                      }


                      static bool amoawm = false;
                      if (edited::Checkbox("[+] SNIPER SCOPE", "Apply In Each Game", &amoawm)) {

                          if (!var::amoawm)
                          {
                              var::amoawm = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(amolocation).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::amoawm = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(amolocation).detach();
                                  });
                              taskThread.detach();
                          }
                      }


                  }
                  edited::EndChild();

                  ImGui::SetCursorPos(ImVec2(content_x + (content_width + 10) / 2, 300));


                  edited::BeginChild("m", "General Functions", ImVec2((content_width - 10) / 2, 205), NULL);
                  {



                      static int circle = 25;
                      if (ImGui::SliderInt("FOV", &circle, 0, 100, "%d%%")) {
                          std::string message = "Fov:" + std::to_string(circle) + "\n";

                      }


                      static int speed = 75;
                      if (ImGui::SliderInt("Speed", &speed, 0, 100, "%d%%")) {
                          std::string message = "Speed:" + std::to_string(speed) + "\n";

                      }

                      static int smooth = 165;
                      if (ImGui::SliderInt("Smoothness", &smooth, 0, 400)) {
                          std::string message = "Smoothness:" + std::to_string(smooth) + "\n";

                      }
                  }


                  edited::EndChild();

              }





              else if (active_tab == 1)
              {
                  edited::BeginChild("q", "VISUAL FUNCTIONS", ImVec2((content_width - 10) / 2, 430), NULL);
                  {

                      static bool chamsmenu = false;
                      if (edited::Checkbox("[+] CHAMS MENU", "Apply In Each Game", &chamsmenu)) {

                          std::thread([]() {


                              mm.chamsmenu();

                              }).detach();

                      }

                      static bool chamsblack = false;
                      if (edited::Checkbox("[+] CHAMS BLACK", "Apply In Each Game", &chamsblack)) {

                          std::thread([]() {


                              mm.chamsblack();

                              }).detach();

                      }
                      static bool chamswithe = false;
                      if (edited::Checkbox("[+] CHAMS WHITE", "Apply In Each Game", &chamswithe)) {

                          std::thread([]() {


                              mm.chamswith();

                              }).detach();

                      }
                      static bool chamstran = false;
                      if (edited::Checkbox("[+] CHAMS TRANSPARENT", "Apply In Each Game", &chamstran)) {

                          std::thread([]() {


                              mm.chamstran();

                              }).detach();

                      }
                      static bool chamsbl = false;
                      if (edited::Checkbox("[+] CHAMS BLUE", "Apply In Each Game", &chamsbl)) {

                          std::thread([]() {


                              mm.chamsblue();

                              }).detach();

                      }







                  }




                  edited::EndChild();



              }




              else if (active_tab == 2)
              {
                  edited::BeginChild("i", "EXTRA FUNCTIONS", ImVec2((content_width - 10) / 2, 430), NULL);
                  {





                      edited::Keybind("BACK JUMP 2019 - KEY", "Assign Key For Back jump", &backjumpkey);


                      edited::Keybind("CAMERA LEFT - KEY", "Assign Key For Caamera Left", &camrakey);






                      edited::Keybind("FAST LINDING - KEY", "Assign Key For Fast Linding", &lindinkey);





                      edited::Keybind("SPEED HACK - KEY", "Assign Key For Speed Hack", &speedkey);





                  }



                  edited::EndChild();

                  ImGui::SameLine(0, 10);
                  ImGui::SetCursorPosY(75);

                  edited::BeginChild("d", "Fake Lag - Key Bind", ImVec2((content_width - 10) / 2, 430), NULL);
                  {


                      if (edited::Checkbox("Fake Lag", "Toggle Anywhere.", &fake_lag))
                      {
                          notificationSystem.AddNotification("Notification", "Fake Lag On", ImGui::GetColorU32(c::accent));


                      }


                      ImGui::SliderFloat("Fake Lag Delay", &fakelag2, 0.0f, 10.0f, "%0.01fS");
                      static int select1 = 0;
                      static int previousSelect4 = -1;
                      const char* items1[2]{ "Automatic", "Manual" };
                      ImGui::Combo("Fake Lag Mode", &select1, items1, IM_ARRAYSIZE(items1), 2);


                      if (select1 != previousSelect4) {

                          if (select1 == 0) {



                          }
                          else if (select1 == 1) {



                          }

                          previousSelect4 = select1;
                      }


                      edited::Keybind("Fake Lag - Key", "Assign Key For Fake Lag", &fakelag_key);


                  }
                  edited::EndChild();
              }







              else if (active_tab == 3)
              {

                  edited::BeginChild("d", "Stream Mode Key Binds", ImVec2((content_width - 10) / 2, 80), NULL);
                  {







                      if (edited::Checkbox("Streamer Mode", "Hides panel and TEAM in stream", &streammode))
                      {

                          stream = !stream;
                          if (stream) {
                              notificationSystem.AddNotification("Done", "Stream Mode Enabled!", ImGui::GetColorU32(c::accent));

                              SetWindowDisplayAffinity(GetActiveWindow(), WDA_EXCLUDEFROMCAPTURE);
                              ITaskbarList* pTaskList = NULL;
                              HRESULT initRet = CoInitialize(NULL);
                              HRESULT createRet = CoCreateInstance(CLSID_TaskbarList,
                                  NULL,
                                  CLSCTX_INPROC_SERVER,
                                  IID_ITaskbarList,
                                  (LPVOID*)&pTaskList);

                              if (createRet == S_OK)
                              {

                                  pTaskList->DeleteTab(GetActiveWindow());

                                  pTaskList->Release();
                              }

                              CoUninitialize();


                          }
                          else {
                              notificationSystem.AddNotification("Done", "Stream Mode Disabled!", ImGui::GetColorU32(c::accent));

                              SetWindowDisplayAffinity(GetActiveWindow(), WDA_NONE);
                              ITaskbarList* pTaskList = NULL;
                              HRESULT initRet = CoInitialize(NULL);
                              HRESULT createRet = CoCreateInstance(CLSID_TaskbarList,
                                  NULL,
                                  CLSCTX_INPROC_SERVER,
                                  IID_ITaskbarList,
                                  (LPVOID*)&pTaskList);

                              if (createRet == S_OK)
                              {
                                  pTaskList->AddTab(GetActiveWindow());

                                  pTaskList->Release();
                              }


                          }

                      }











                  }
                  edited::EndChild();


                  ImGui::SameLine(0, 10);
                  ImGui::SetCursorPosY(75);

                  edited::BeginChild("d", "Streamer Key Binds", ImVec2((content_width - 10) / 2, 80), NULL);
                  {

                      edited::Keybind("Streamer Mode - Key", "Assign Key For Streamer Mode", &streamer_modekey);



                  }



                  edited::EndChild();
              }
              else if (active_tab == 4)

              {
                  edited::BeginChild("g", "Settings", ImVec2((content_width - 10) / 2, 430), NULL);



                  {

                      static bool resetgust = false;
                      if (edited::Checkbox("[+] REMOVE CONT BOT", "activ in login page", &resetgust)) {

                          if (!var::reset)
                          {
                              var::reset = true;

                              std::thread taskThread([]()
                                  {
                                      std::thread(RESETGUEST).detach();
                                  });
                              taskThread.detach();
                          }
                          else
                          {
                              var::reset = false;

                              std::thread taskThread([]()
                                  {
                                      std::thread(RESETGUEST).detach();
                                  });
                              taskThread.detach();
                          }
                      }

                      /*ImGui::Text("Selecciona tu crosshair:");

                      CrosshairPreview(1); ImGui::SameLine();
                      CrosshairPreview(2); ImGui::SameLine();
                      CrosshairPreview(3);

                      CrosshairPreview(4); ImGui::SameLine();
                      CrosshairPreview(5); ImGui::SameLine();
                      CrosshairPreview(6);

                      CrosshairPreview(7); ImGui::SameLine();
                      CrosshairPreview(8); ImGui::SameLine();
                      CrosshairPreview(9);

                      ImGui::ColorEdit4("Color Crosshair", (float*)&DrawUICross);*/


                      ImGui::Spacing();
                  }



                  edited::EndChild();

                  ImGui::SameLine(0, 10);
                  ImGui::SetCursorPosY(75);

                  edited::BeginChild("p", "Design", ImVec2((content_width - 10) / 2, 430), NULL);
                  {
                      edited::ColorEdit4("ImGui Color", "Customize The Main Color Of The ImGui.", color, picker_flags);




                      edited::Checkbox("Rgb Panel", "", &RGBBB);




                      /* edited::SliderInt("Speed (ms)", "Color Change Panel", &color_change_speed, 500, 5000, "%d ms");*/




                      static int selected = 0;
                      static int previousSelectParticle = -1;
                      const char* Particleitems[3]{ "Line", "Dot", "Triangle" };

                      ImGui::Combo("Particle Type", &selected, Particleitems, IM_ARRAYSIZE(Particleitems), 3);
                      if (selected != previousSelectParticle) {

                          if (selected == 0)
                          {
                              LineRunning = true;
                              DotRunning = false;
                              TriangleRunning = false;
                          }
                          else if (selected == 1)
                          {
                              LineRunning = false;
                              DotRunning = true;
                              TriangleRunning = false;
                          }
                          else if (selected == 2)
                          {
                              LineRunning = false;
                              DotRunning = false;
                              TriangleRunning = true;
                          }
                          previousSelectParticle = selected;
                      }


                      ImGui::SetCursorPos(ImVec2(110, ImGui::GetCursorPosY() + 15));
                      ImGui::PushFont(font::tab_font);
                      ImGui::TextColored(c::accent, "Press");
                      ImGui::SameLine();
                      ImGui::TextColored(ImVec4(1.f, 1.f, 1.f, 0.5f), "F2");
                      ImGui::SameLine();
                      ImGui::TextColored(c::accent, "to Hide the Menu");
                      ImGui::PopFont();




                  }
                  edited::EndChild();

              }

              ImGui::PopStyleVar();

              notificationSystem.DrawNotifications();
          }

          move_window();

          ImGui::End();
          RenderBlur(hwnd);

        }
      }
    }

    if (RGBBB) {
      auto now = std::chrono::steady_clock::now();
      auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
          now - last_color_change);

      // Change color based on user-defined speed
      if (duration.count() >= color_change_speed) {
        // Predefined colors array
        float auto_colors[][4] = {
            {255.0f, 0.0f, 0.0f, 255.0f},   // Red
            {0.0f, 255.0f, 0.0f, 255.0f},   // Green
            {0.0f, 0.0f, 255.0f, 255.0f},   // Blue
            {255.0f, 255.0f, 0.0f, 255.0f}, // Yellow
            {255.0f, 0.0f, 255.0f, 255.0f}, // Magenta
            {0.0f, 255.0f, 255.0f, 255.0f}, // Cyan
            {255.0f, 128.0f, 0.0f, 255.0f}, // Orange
            {128.0f, 0.0f, 255.0f, 255.0f}  // Purple
        };

        // Apply next color automatically
        color_edit[0] = auto_colors[auto_color_index][0];
        color_edit[1] = auto_colors[auto_color_index][1];
        color_edit[2] = auto_colors[auto_color_index][2];
        color_edit[3] = auto_colors[auto_color_index][3];

        // Move to next color
        auto_color_index = (auto_color_index + 1) % 8;
        last_color_change = now;
      }
    }

    ImGui::Render();

    const float clear_color_with_alpha[4] = {0.f};

    g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView,
                                            nullptr);
    g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView,
                                               clear_color_with_alpha);
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

    g_pSwapChain->Present(1, 0);
  }

  ImGui_ImplDX11_Shutdown();
  ImGui_ImplWin32_Shutdown();
  ImGui::DestroyContext();

  CleanupDeviceD3D();
  ::DestroyWindow(hwnd);
  ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

  return 0;
}
