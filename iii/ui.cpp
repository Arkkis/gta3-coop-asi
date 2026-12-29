// ui.cpp -- GTA III 1.0: what a player sees and types without test switches: the co-op HUD lines, the user files folder, the clipboard.
// The keys need no hook: the exe's keyboard handler fills CPad::TempKeyState, UpdatePads copies it to NewKeyState (0x4929E0).
#include "engine.h"
#include "coop.h"
#include "../core/src/patch.h"
#include "../core/src/game.h"
#include <windows.h>
extern bool coopAudit;	// COOP_AUDIT, read once (coop.cpp)

typedef void (__cdecl *VoidFn)(void);
static VoidFn drawFonts;

// Render2dStuff (0x48E3xx) ends ... PrintErrorMessage; CFont::DrawFonts: co-op draws CCoop::DrawHud between them.
static void __cdecl
DrawFontsHook(void)
{
	CCoop::DrawHud();
	drawFonts();
}

// coop3.ini beside the plugin: [keys] host, join, online (F1-F12, a letter or a digit) chat (the same, or empty), paste (one, with Ctrl);
// trainers and mod menus take F keys. No file, or a line missing or unreadable: the default
void GameReadKeys(void)
{
	char path[MAX_PATH];
	HMODULE self;
	if(!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)&GameReadKeys,
		&self)
		|| !GetModuleFileNameA(self, path, sizeof(path)))
		return;
	char *dot = strrchr(path, '.');
	if(!dot || dot + 5 > path + sizeof(path)) return;
	strcpy(dot, ".ini");
	static const char *names[5] = { "host", "join", "online", "paste", "chat" };
	for(int i = 0; i < 5; i++){
		char v[16];
		GetPrivateProfileStringA("keys", names[i], "?", v, sizeof(v), path);
		if(!v[0] && i == 4) CCoop::keys[i] = 0;	// chat= with nothing after it: no chat here
		if(!v[0] || !strcmp(v, "?")) continue;
		CharUpperA(v);
		int f = v[0] == 'F' && v[1] ? atoi(v + 1) : 0;
		if(i != 3 && f >= 1 && f <= 12) CCoop::keys[i] = f;
		else if(!v[1] && ((v[0] >= 'A' && v[0] <= 'Z') || (v[0] >= '0' && v[0] <= '9'))) CCoop::keys[i] = v[0];
		else
			printf("[COOP] coop3.ini: %s=%s is no key (F1-F12, a letter or a digit%s): the default stays\n",
				names[i], v, i == 3 ? "; paste takes no F key" : "");
	}
	printf("[COOP] keys: host %s, join %s, online %s, paste Ctrl+%s, chat %s\n",
		CCoop::KeyName(0), CCoop::KeyName(1), CCoop::KeyName(2), CCoop::KeyName(3), CCoop::KeyName(4));
}

// the HUD's scale beside the widescreen fix (core/src/coreui.cpp), at the screen's size
float AsiHudScaleX(void) { return CoreHudScaleX(RsGlobal.width, RsGlobal.height); }
float AsiHudScaleY(void) { return CoreHudScaleY(RsGlobal.width, RsGlobal.height); }

void
GameUiHooks(void)	// part of the core feature (game.cpp): the co-op HUD lines, the only way to see hosting and joining
{
	drawFonts = (VoidFn)patch::Call(SITE_DrawFontsHook_call, DrawFontsHook);	// call to CFont::DrawFonts in 0x48DA50+0x9F3 (an unnamed function)
}

// ---- no replay while linked (): F1 played this game's recording over the other player's world. CReplay::Update
// (0x593170) logs the ignored key and does not run while linked, its TriggerPlayback call (0x593210) is skipped while linked
typedef void (__cdecl *ReplayFn)(void);
static ReplayFn replayUpdate;
static void __cdecl ReplayUpdateHook(void)
{
	// and no recording: co-op's frames (mirrors, the second population pass) outgrew the exe's slack and the last of its static record
	// buffers ran over the time-cycle tables and CModelInfo::ms_modelInfoPtrs behind it (guest crashes in GetBoundRect, an
	// entry holding a stray float; COOP_GUARDMI catches RecordThisFrame writing 0x83D000)
	// (CReplay::Mode MODE_RECORD: a replay already playing when the link came up runs to its end; skipped, the game stayed in it)
	if(CCoop::IsLinked() && *(uint8 *)EXE_AT(0x95CD5B) == 0){
		if(CPad::GetPad(0)->GetFJustDown(0)) printf("[COOP] replay key ignored: linked\n");
		return;
	}
	replayUpdate();
}
// The menu while linked (SwitchMenuOnAndOff): the world goes on behind it -- the exe's user pause stopped the world
// step, and with it every state packet the co-op frame sends after it: the other side timed the link out (guest_pause_newgame) -- and the keys
// and mouse that work the menu are hidden from the world step, put back after CGame::Process (the menu's next "just pressed" needs them)
static void (__cdecl *startUserPause)(void);
static void __cdecl UserPauseHook(void) { if(!CCoop::IsLinked()) startUserPause(); }
typedef void (__thiscall *MenuProcFn)(void *);
static MenuProcFn menuProcess;
static uint8 menuPad[0x54], menuMouse[0x10];
static bool menuPadHidden;
static void CoopPageBeforeProcess(void *menu);
static void CoopPageAfterProcess(void *menu, bool mainMenu);
static void __fastcall MenuProcessHook(void *menu, int)
{
	CoopPageBeforeProcess(menu);
	if(!CCoop::NameTyping()) menuProcess(menu);	// typing the name: no key works the menu
	CoopPageAfterProcess(menu, false);
	menuPadHidden = MenuActiveFlag(menu) && CCoop::IsLinked();
	if(menuPadHidden){
		uint8 *pad = (uint8 *)CPad::GetPad(0), *mouse = (uint8 *)EXE_AT(0x8809F0);	// NewState, OldState (0x2A each); CPad::NewMouseControllerState
		memcpy(menuPad, pad, sizeof(menuPad));
		memcpy(menuMouse, mouse, sizeof(menuMouse));
		memset(pad, 0, sizeof(menuPad));
		*(float *)(mouse + 8) = *(float *)(mouse + 12) = 0.0f;
	}
}
void GameMenuPadBack(void)	// game.cpp, after CGame::Process
{
	if(!menuPadHidden) return;
	menuPadHidden = false;
	// CPad::NewMouseControllerState
	memcpy(CPad::GetPad(0), menuPad, sizeof(menuPad));
	memcpy((void *)EXE_AT(0x8809F0), menuMouse, sizeof(menuMouse));
}
typedef void (__cdecl *TriggerFn)(uint8, float, float, float, bool);
static TriggerFn triggerPlayback;
static void __cdecl
TriggerHook(uint8 mode, float x, float y, float z, bool loadIp)
{
	if(!CCoop::IsLinked()) triggerPlayback(mode, x, y, z, loadIp);
}

void
GameReplayHooks(void)
{
	patch::Begin("replay off while linked");
	replayUpdate = (ReplayFn)patch::Hook(FN_unnamed_593170, ReplayUpdateHook, 7);	// in 0x592FE0+0x190 (an unnamed function)
	triggerPlayback = (TriggerFn)patch::Call(SITE_TriggerHook_call, TriggerHook);	// call to 0x596030 in 0x592FE0+0x230 (an unnamed function)
	patch::End();
	patch::Begin("the world goes on behind the menu while linked");
	// CMenuManager::SwitchMenuOnAndOff's CTimer::StartUserPause
	startUserPause = (void (__cdecl *)(void))patch::Call(SITE_UserPauseHook_call, UserPauseHook);
	menuProcess = (MenuProcFn)patch::Call(SITE_MenuProcessHook_call, MenuProcessHook);	// CGame::Process's FrontEndMenuManager.Process
	patch::End();
}

// ---- what the shared files draw and tune that the exe has no function for (own bodies over the exe's own calls)

// the radio. cMusicManager: initialised +0, next track +3, playing track +4, player in car +10, tracks from +12 (length, position, time of
// the last position check); the sample manager's stream calls take the stream number last (0).
#define MM(type, off) (*(type *)((char *)this + (off)))
static void *const sm = (void *)ADDR_unnamed_7341E0;	// data, used by cAudioCollisionManager::AddCollisionToRequestedQueue
void cMusicManager::RetuneToCar(void)
{
	if(!MM(bool, 0) || !MM(bool, 10)) return;
	CVehicle *v = FindPlayerVehicle();
	if(!v) return;
	// 10: the police radio
	MM(uint8, 3) = ((bool (__thiscall *)(cMusicManager *, CVehicle *))FN_cMusicManager_UsesPoliceRadio)(this, v) ? 10 : v->m_nRadioStation;
}
// the playing station's stream position (the exe's station clock stops 90 s after its last start)
uint32 cMusicManager::RadioPosNow(uint8 station)
{
	// 0x568290 unnamed function, called by cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience and
	// cMusicManager::ServiceAnnouncement; 0x568130 unnamed function, called by cMusicManager::ServiceAmbience and
	// cMusicManager::PlayFrontEndTrack and cMusicManager::ServiceAnnouncement
	if(MM(bool, 0) && MM(uint8, 4) == station && ((bool (__thiscall *)(void *, uint8))FN_unnamed_568290)(sm, 0))
		return ((int32 (__thiscall *)(void *, uint8))FN_unnamed_568130)(sm, 0);
	// GetTrackStartPos, which divides by the track's length: 0 in a game with no sound
	return MM(uint32, 12 + 12 * station) ? ((uint32 (__thiscall *)(cMusicManager *, uint8))FN_cMusicManager_GetTrackStartPos)(this, station) : 0;
}
void cMusicManager::SyncRadioPosition(uint8 station, uint32 pos)
{
	uint32 *t = &MM(uint32, 12 + 12 * station), now = *(uint32 *)ADDR_CTimer_m_snTimeInMillisecondsPauseMode;	// the timer that runs in menus
	if(!MM(bool, 0) || station >= 10 || t[0] == 0) return;
	// the next start of this station begins where the host is
	pos %= t[0];
	t[1] = pos;
	t[2] = now;
	// unnamed function, called by cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience and
	// cMusicManager::ServiceAnnouncement
	if(MM(uint8, 4) != station || MM(uint8, 3) != station || !MM(bool, 10) || !((bool (__thiscall *)(void *, uint8))FN_unnamed_568290)(sm, 0))
		return;
	// unnamed function, called by cMusicManager::ServiceAmbience and cMusicManager::PlayFrontEndTrack and
	// cMusicManager::ServiceAnnouncement
	int32 here = ((int32 (__thiscall *)(void *, uint8))FN_unnamed_568130)(sm, 0), len = t[0], off = (int32)(pos - here);
	if(off > len/2) off -= len;
	if(off < -len/2) off += len;
	// playing it now: a lasting offset is sought away, once in 15 s at most
	static uint32 lastSeek[10];
	static int offCount[10];
	if(off > 1500 || off < -1500) offCount[station]++; else offCount[station] = 0;
	if(!offCount[station] && coopAudit){
		static uint32 lastOk;
		if(now - lastOk > 5000){
			lastOk = now;
			printf("[COOP] radio %d in step with the host (%d ms off)\n", station, off);
		}
	}
	if(offCount[station] < 2 || (lastSeek[station] && now - lastSeek[station] <= 15000)) return;
	lastSeek[station] = now;
	offCount[station] = 0;
	// unnamed function, called by cMusicManager::ServiceAmbience and cMusicManager::Terminate and cMusicManager::Service
	((void (__thiscall *)(void *, uint8))FN_unnamed_5680E0)(sm, 0);
	// unnamed function, called by cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience and
	// cMusicManager::ServiceAnnouncement
	((void (__thiscall *)(void *, uint8, uint32, uint8))FN_unnamed_567D80)(sm, station, pos, 0);
	// unnamed function, called by cMusicManager::ServiceGameMode and cMusicManager::ServiceFrontEndMode and cMusicManager::ServiceAmbience
	((void (__thiscall *)(void *, uint8, uint8, uint8, uint8))FN_unnamed_5681D0)(sm, 100, 63, 0, 0);
	printf("[COOP] radio %d re-seeked by %d ms to the host's position (stream said %d, host %u)\n", station, off, here, pos);
}

// game.cpp: menuPending, then DoSettingsBeforeStartingAGame
void
GameMenuCoopStart(int mode)
{
	CCoop::MenuStart(mode);
}

// ---- the CO-OP page of the menu. The main menu and the pause menu get a
// CO-OP row before Quit, leading to the exe's unused multiplayer page 21 (its own background): HOST, HOST ONLINE, JOIN, DISCONNECT, REPORT BUG,
// PLAYER, CO-OP: ON/OFF, FRAME RATE, REVIVE, PLAYER TAG, PLAYER NAME, BACK. Each leads to another unused page (29, 32, 33,
// 30 for DISCONNECT, the PS2 memory card test page 20 for REPORT BUG, the PS2 no-card page 25 for PLAYER,
// 19 for CO-OP: ON/OFF, the PS2 save-failed page 22 for FRAME RATE,
// its twin 23 for REVIVE: none with a value drawn beside the row that leads to it; 28, the map choice, drew the map name over REPORT BUG,
// 31, the game type, its name over PLAYER; PLAYER TAG and PLAYER NAME share REVIVE's, the row picked tells them apart) that is
// seen after the menu's Process and turned back to the CO-OP page before anything draws it: from the main menu a co-op new game
// (CCoop::MenuStart 1, 2, 3), from the pause menu the running game's F9, F11, F10 (CCoop::MenuKey) and the menu closes. A menu table
// another mod changed is left alone (logged).
struct MenuRow { int32 action; char name[8]; int32 slot, target; };
struct MenuPage { char name[8]; int32 shown, prev[2], parent[2]; MenuRow row[18]; };
static MenuPage *const menuPages = (MenuPage *)ADDR_aScreens;	// aScreens
static const int pageCoop = 21, pageHost = 29, pageOnline = 32, pageJoin = 33, pageDisc = 30, pageBug = 20, pageSkin = 25,
	pageOnOff = 19, pageFps = 22, pageRevive = 23, pageMain = 51, pagePause = 52, pageQuit = 42,
	actChange = 2;
static const int rowPlayers = 9, rowTag = 10, rowName = 11;	// PLAYERS', PLAYER TAG's and PLAYER NAME's rows on the CO-OP page
static bool coopPage;
static int coopRowBefore = -1;	// the CO-OP page's highlighted row as the menu's Process began (picking a row resets it), -1 another page

static void
CoopPageBeforeProcess(void *menu)
{
	coopRowBefore = coopPage && MenuCurrScreen(menu) == pageCoop ? MenuCurrOption(menu) : -1;
}

static bool
InsertMenuRow(MenuPage &p, int at, const MenuRow &r)
{
	if(p.row[17].action || p.row[17].name[0]) return false;
	memmove(&p.row[at + 1], &p.row[at], (17 - at) * sizeof(MenuRow));
	p.row[at] = r;
	return true;
}

static void
CoopPageAfterProcess(void *menu, bool mainMenu)
{
	if(!coopPage) return;
	CCoop::NameMenuFrame(MenuActiveFlag(menu) && MenuCurrScreen(menu) == pageCoop);
	int32 &screen = MenuCurrScreen(menu), &option = MenuCurrOption(menu);
	int pick = screen == pageHost ? 1 : screen == pageOnline ? 2 : screen == pageJoin ? 3 : screen == pageDisc ? 4 : screen == pageBug ? 5 :
		screen == pageSkin ? 6 : screen == pageOnOff ? 7 : screen == pageFps ? 8 : screen == pageRevive ? 9 : 0;
	if(!pick) return;
	if(pick == 9 && coopRowBefore >= rowPlayers && coopRowBefore <= rowName) pick = coopRowBefore + 1;
	screen = pageCoop;
	option = pick - 1;
	if(pick == 6){	// PLAYER: the next skin, the menu stays
		CCoop::SkinMenuNext();
		return;
	}
	if(pick == 7){	// CO-OP: ON/OFF, the menu stays open (the row's text follows)
		Log("[COOP] menu: CO-OP > CO-OP %s", CCoop::off ? "ON" : "OFF");
		CCoop::SetOff(!CCoop::off);
		return;
	}
	if(pick == 8){	// FRAME RATE: 30 <-> 60, the menu stays open (the row's text follows)
		CCoop::FpsMenuNext();
		return;
	}
	if(pick == 9){	// REVIVE: on <-> off, the host's (the row's text follows)
		CCoop::ReviveMenuNext();
		return;
	}
	if(pick == rowPlayers + 1){	// PLAYERS: the number typed into the row, the menu stays open
		CCoop::PlayersMenuPick();
		return;
	}
	if(pick == rowTag + 1){	// PLAYER TAG: on <-> off, the menu stays open (the row's text follows)
		CCoop::TagMenuNext();
		return;
	}
	if(pick == rowName + 1){	// PLAYER NAME: typed into the row, the menu stays open
		CCoop::NameMenuPick();
		return;
	}
	if(pick == 5){	// REPORT BUG: the crash handler's report window opens beside the game; the pause menu closes
		Log("[COOP] menu: CO-OP > REPORT BUG from the %s menu", mainMenu ? "main" : "pause");
		CCoop::ReportBug(!mainMenu);
		if(!mainMenu) *(bool *)EXE_AT(0x95CD6A) = true;	// CMenuManager::m_bShutDownFrontEndRequested
		return;
	}
	if(pick == 4){	// DISCONNECT
		Log("[COOP] menu: CO-OP > DISCONNECT from the %s menu", mainMenu ? "main" : "pause");
		CCoop::Disconnect();
		if(!mainMenu) *(bool *)EXE_AT(0x95CD6A) = true;	// CMenuManager::m_bShutDownFrontEndRequested
		return;
	}
	Log("[COOP] menu: CO-OP > %s from the %s menu", pick == 1 ? "HOST" : pick == 2 ? "HOST ONLINE" : "JOIN", mainMenu ? "main" : "pause");
	if(mainMenu) GameMenuCoopStart(pick);
	else{
		CCoop::MenuKey(pick == 1 ? 8 : pick == 2 ? 10 : 9);
		*(bool *)EXE_AT(0x95CD6A) = true;	// CMenuManager::m_bShutDownFrontEndRequested: back to the game
	}
}
// The page's 13 rows, started where the exe starts a page without a place of its own (40, 24 apart), put BACK under the title bar: start higher.
// The exe sets the first row's y just before its call to CFont::SetFontStyle, 13 dwords above the argument.
static const int coopPageTop = -36;
typedef void (__cdecl *SetFontStyleFn)(int);
static SetFontStyleFn menuFontStyle;
static void __cdecl
MenuPageStartHook(int style)
{
	int32 *volatile arg = (int32 *)&style;	// volatile: the compiler drops a write it knows is outside the argument
	if(coopPage && MenuCurrScreen((void *)ADDR_FrontEndMenuManager) == pageCoop) arg[13] = coopPageTop;
	menuFontStyle(style);
}

static MenuProcFn idleProcess;
typedef wchar *(__thiscall *TextGetFn)(void *, const char *);
static TextGetFn textGet;
// CText::Get: the page's rows
static wchar *__fastcall
TextGetHook(void *text, void *, const char *key)
{
	if(key && !strcmp(key, "CO_ONOF")){	// the CO-OP page's switch reads its state
		static wchar onOff[16];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::off ? "CO-OP: OFF" : "CO-OP: ON", onOff);
		return onOff;
	}
	if(key && !strcmp(key, "CO_FPS")){	// and the FRAME RATE row its rate
		static wchar fps[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::FpsMenuText(), fps);
		return fps;
	}
	if(key && !strcmp(key, "CO_REV")){	// and the REVIVE row its setting
		static wchar rev[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::ReviveMenuText(), rev);
		return rev;
	}
	if(key && !strcmp(key, "CO_PLRS")){	// and the PLAYERS row the number, also while it is typed
		static wchar players[64];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::PlayersMenuText(), players);
		return players;
	}
	if(key && !strcmp(key, "CO_TAG")){	// and the PLAYER TAG row its setting
		static wchar tag[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::TagMenuText(), tag);
		return tag;
	}
	if(key && !strcmp(key, "CO_NAME")){	// and the PLAYER NAME row the name, also while it is typed
		static wchar name[64];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::NameMenuText(), name);
		return name;
	}
	const unsigned short *m = key && !strcmp(key, "CO_SKIN") ? CCoop::SkinMenuText() : CoreMenuText(key);
	return m ? (wchar *)m : textGet(text, key);
}
// FrontendIdle's: no game yet
static void __fastcall
MainMenuProcessHook(void *menu, int)
{
	CoopPageBeforeProcess(menu);
	if(!CCoop::NameTyping()) idleProcess(menu);
	CoopPageAfterProcess(menu, true);
}

// test only (COOP_MENUSTART, game.cpp): step 0 opens the page on the row, step 1 picks it as the exe's ChangeScreen would; false: no page
bool
GameMenuPageTest(int mode, int step)
{
	if(!coopPage) return false;
	int32 &screen = *(int32 *)(ADDR_FrontEndMenuManager + 0x548), &option = *(int32 *)(ADDR_FrontEndMenuManager + 0x54C);	// FrontEndMenuManager
	if(step == 0){
		screen = pageCoop;
		option = mode - 1;
		Log("[COOP] test: the CO-OP page opened on row %d", mode - 1);
	}
	else screen = mode == 1 ? pageHost : mode == 2 ? pageOnline : pageJoin;
	return true;
}

// game.cpp, the first front-end frame (the main menu is up before the other hooks go in), else hooks.cpp GameOptionalEngineHooks
void
GameMenuPageHooks(void)
{
	static bool tried;
	if(tried) return;
	tried = true;
	MenuPage *p = menuPages;
	if(strcmp(p[pageCoop].name, "FET_MP") || strcmp(p[pageMain].row[2].name, "FEM_QT") || strcmp(p[pagePause].row[5].name, "FEM_QT")){
		Log("[COOP] patch: the CO-OP menu page OFF: the menu table is not the original's (another mod changed it)");
		return;
	}
	patch::Begin("the CO-OP menu page");
	textGet = (TextGetFn)patch::Hook(FN_CText_Get, TextGetHook, 5);	// CText::Get
	// FrontendIdle's FrontEndMenuManager.Process (the pause menu's: MenuProcessHook)
	idleProcess = (MenuProcFn)patch::Call(SITE_MainMenuProcessHook_call, MainMenuProcessHook);
	menuFontStyle = (SetFontStyleFn)patch::Call(SITE_MenuPageStartHook_call, MenuPageStartHook);
	if(patch::End()){
		MenuPage &c = p[pageCoop];
		memset(&c, 0, sizeof(c));
		// back to NONE (main or pause menu), on its CO-OP row
		strcpy(c.name, "CO_MENU");
		c.shown = 1;
		c.parent[0] = 2;
		c.parent[1] = 5;
		const char *rows[] = { "CO_HOST", "CO_ONLN", "CO_JOIN", "CO_DISC", "CO_BUG", "CO_SKIN", "CO_ONOF", "CO_FPS", "CO_REV", "CO_PLRS", "CO_TAG", "CO_NAME",
			"FEDS_TB" };
		const int to[] = { pageHost, pageOnline, pageJoin, pageDisc, pageBug, pageSkin, pageOnOff, pageFps, pageRevive, pageRevive, pageRevive, pageRevive, 0 };
		for(int i = 0; i < (int)ARRAY_SIZE(rows); i++){
			c.row[i].action = actChange;
			strcpy(c.row[i].name, rows[i]);
			c.row[i].target = to[i];
		}
		MenuRow r = { actChange, "CO_MENU", 0, pageCoop };
		InsertMenuRow(p[pageMain], 2, r);
		InsertMenuRow(p[pagePause], 5, r);
		// Quit moved down a row
		p[pageQuit].parent[0] = 3;
		p[pageQuit].parent[1] = 6;
		coopPage = true;
		Log("[COOP] menu: CO-OP page in (main menu row 2, pause menu row 5)");
	}
}
