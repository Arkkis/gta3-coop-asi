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
// the PLAYER NAME row is typed into or a KEYS row waits for its key: no key works the menu
static bool MenuTyping(void) { return CCoop::NameTyping() || CCoop::SettingsTyping(); }
static int MenuHostLoads(void);
static void CoopPageBeforeProcess(void *menu);
static void CoopPageAfterProcess(void *menu, bool mainMenu);
static void __fastcall MenuProcessHook(void *menu, int)
{
	CoopPageBeforeProcess(menu);
	if(!MenuTyping()) menuProcess(menu);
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
// and the world is drawn behind the menu, its picture dimmed (as in Vice City): a character picked on the PLAYER row is seen at once.
// Idle draws no world under an active menu unless this flag of the menu's is set; the exe only ever clears it
static bool menuOverWorld;
typedef void (__thiscall *SpriteDrawFn)(CSprite2d *, const CRect &, const CRGBA &);
static SpriteDrawFn menuPicture, menuLastPicture;
static void (__cdecl *menuBlack)(const CRect &, const CRGBA &);
static void __fastcall
MenuPictureHook(CSprite2d *s, int, const CRect &r, const CRGBA &c)
{
	if(!menuOverWorld){
		menuPicture(s, r, c);
		return;
	}
	void (__cdecl *state)(int, int) = (void (__cdecl *)(int, int))FN_RwRenderStateSet;
	state(10, 5);	// blend by alpha: rwRENDERSTATESRCBLEND rwBLENDSRCALPHA
	state(11, 6);	// rwRENDERSTATEDESTBLEND rwBLENDINVSRCALPHA
	CSprite2d::DrawRect(r, CRGBA(0, 0, 0, 30));
	state(12, 1);	// rwRENDERSTATEVERTEXALPHAENABLE
	menuPicture(s, r, CRGBA(c.r, c.g, c.b, (uint8)(c.a*25/255)));
}
static void __fastcall
MenuLastPictureHook(CSprite2d *s, int, const CRect &r, const CRGBA &c)
{
	if(!menuOverWorld) menuLastPicture(s, r, c);
}
static void __cdecl
MenuBlackHook(const CRect &r, const CRGBA &c)
{
	if(!menuOverWorld) menuBlack(r, c);
}
void GameMenuPadBack(void)	// game.cpp, after CGame::Process
{
	if(int mode = MenuHostLoads()) CCoop::HostLoadedGame(mode);
	menuOverWorld = MenuActiveFlag((void *)ADDR_FrontEndMenuManager) && CCoop::IsLinked();
	*(bool *)(ADDR_FrontEndMenuManager + 0x452) = menuOverWorld;	// m_bRenderGameInMenu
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
	for(uintptr_t at : SITES_MenuPictureHook_calls) menuPicture = (SpriteDrawFn)patch::Call(at, MenuPictureHook);
	menuLastPicture = (SpriteDrawFn)patch::Call(SITE_MenuLastPictureHook_call, MenuLastPictureHook);
	menuBlack = (void (__cdecl *)(const CRect &, const CRGBA &))patch::Call(SITE_MenuBlackHook_call, MenuBlackHook);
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
// CO-OP row before Quit, leading to the exe's unused multiplayer page 21 (its own background): HOST, HOST ONLINE, JOIN, DISCONNECT, the
// sub-menus PLAYER, GAME, KEYS, NETWORK AND UPDATES (the core's lists, coop_settings.cpp), REPORT BUG, BACK. HOST to JOIN, DISCONNECT and
// REPORT BUG each lead to another unused page (29, 32, 33, 30, the PS2 memory card test page 20), a sub-menu's row to the PS2 page 23
// (none with a value drawn beside the row that leads to it; 28, the map choice, drew the map name over REPORT BUG, 31, the game type, its
// name over PLAYER), that is seen after the menu's Process and turned back before anything draws it: from the main menu a co-op new game
// (CCoop::MenuStart 1, 2, 3), from the pause menu the running game's F9, F11, F10 (CCoop::MenuKey) and the menu closes. A menu table
// another mod changed is left alone (logged). The sub-menus share page 50, the server filter of the same unused multiplayer, filled with
// the picked one's rows as it opens.
struct MenuRow { int32 action; char name[8]; int32 slot, target; };
struct MenuPage { char name[8]; int32 shown, prev[2], parent[2]; MenuRow row[18]; };
static MenuPage *const menuPages = (MenuPage *)ADDR_aScreens;	// aScreens
static const int pageCoop = 21, pageHost = 29, pageOnline = 32, pageJoin = 33, pageDisc = 30, pageBug = 20, pageRow = 23, pageSets = 50,
	pageMain = 51, pagePause = 52, pageQuit = 42, actChange = 2;	// pageRow: a setting's row leads there
static bool coopPage;
// HOST and HOST ONLINE from the main menu: the exe's load page 8 with NEW GAME after its slots, for this visit only. A slot goes on
// through the exe's own confirm (11) and loading (14) pages, the error pages (16, 49) lead back; the loaded game's first frame hosts it
// (GameMenuPadBack)
static const int pageLoad = 8, pageLoadConfirm = 11, pageLoading = 14, pageLoadError = 16, pageLoadBad = 49, rowNewGame = 9;
static int hostChoice;	// 1 HOST, 2 HOST ONLINE: the load page is the host's choice; 0 it is the game's own
static MenuPage loadPageKept;	// the game's own load page while hostChoice is set
static int coopScreenBefore, coopRowBefore;	// the page and its highlighted row as the menu's Process began (picking a row resets it)

static void
CoopPageBeforeProcess(void *menu)
{
	coopScreenBefore = MenuCurrScreen(menu);
	coopRowBefore = MenuCurrOption(menu);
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
SetMenuRow(MenuPage &p, int i, const char *name, int target)
{
	p.row[i].action = actChange;
	snprintf(p.row[i].name, sizeof(p.row[i].name), "%s", name);
	p.row[i].target = target;
}

// 1 or 2: the choice still open, taken. In a game's first frame that means a save was loaded from the page to host with
static int
MenuHostLoads(void)
{
	int mode = hostChoice;
	if(mode) menuPages[pageLoad] = loadPageKept;
	hostChoice = 0;
	return mode;
}

static void
OpenHostChoice(void *menu, int mode)
{
	MenuPage &p = menuPages[pageLoad];
	if(strcmp(p.name, "FET_LG") || strcmp(p.row[0].name, "FESZ_CA") || strcmp(p.row[rowNewGame - 1].name, "FEM_SL7")
		|| p.row[rowNewGame].action || p.row[rowNewGame].name[0]){
		Log("[COOP] menu: the load page is not the original's (another mod changed it): HOST starts a new game");
		GameMenuCoopStart(mode);
		return;
	}
	loadPageKept = p;
	hostChoice = mode;
	snprintf(p.name, sizeof(p.name), "%s", mode == 2 ? "CO_ONLN" : "CO_HOST");
	p.prev[0] = p.prev[1] = pageCoop;
	p.parent[0] = p.parent[1] = mode - 1;
	p.row[0].target = pageCoop;	// CANCEL
	SetMenuRow(p, rowNewGame, "CO_NEW", pageRow);
	((void (__thiscall *)(void *))FN_C_PcSave_PopulateSlotInfo)((void *)ADDR_PcSaveHelper);
	MenuCurrScreen(menu) = pageLoad;
	MenuCurrOption(menu) = rowNewGame;
}

// page 50 becomes the sub-menu whose row on the CO-OP page was picked; its way back is that row
static void
FillSettingsPage(const char *page, int fromRow)
{
	MenuPage &s = menuPages[pageSets];
	memset(&s, 0, sizeof(s));
	snprintf(s.name, sizeof(s.name), "%s", page);
	s.shown = 1;
	s.prev[0] = s.prev[1] = pageCoop;
	s.parent[0] = s.parent[1] = fromRow;
	int n = 0;
	for(const char *row; (row = CCoop::SettingsPageRow(page, n)) != nil; n++) SetMenuRow(s, n, row, pageRow);
	if(!strcmp(page, "CO_MGAM")) SetMenuRow(s, n++, "CO_SMS", pageRow);	// core/src/mouse.cpp
	SetMenuRow(s, n, "FEDS_TB", 0);
}

// the CO-OP menu's PLAYER row is the highlighted one
static bool
OnPlayerRow(void *menu)
{
	int32 screen = MenuCurrScreen(menu), option = MenuCurrOption(menu);
	return MenuActiveFlag(menu) && (screen == pageCoop || screen == pageSets) && option >= 0 && option < (int)ARRAY_SIZE(menuPages[0].row)
		&& !strcmp(menuPages[screen].row[option].name, "CO_SKIN");
}

static void
CoopPageAfterProcess(void *menu, bool mainMenu)
{
	if(!coopPage) return;
	int32 &screen = MenuCurrScreen(menu), &option = MenuCurrOption(menu);
	bool shown = MenuActiveFlag(menu) && (screen == pageCoop || screen == pageSets);
	CCoop::NameMenuFrame(shown);
	CCoop::SettingsMenuFrame(shown);
	CCoop::SkinMenuFrame(!MenuTyping() && OnPlayerRow(menu));
	if(screen == pageSets && coopScreenBefore == pageCoop){	// a sub-menu: its rows, their values fresh from the ini
		CCoop::SettingsMenuLoad();
		FillSettingsPage(menuPages[pageCoop].row[coopRowBefore].name, coopRowBefore);
		return;
	}
	if(screen == pageRow && (coopScreenBefore == pageSets || coopScreenBefore == pageCoop)){	// a setting: it changes in its row, the menu stays open
		screen = coopScreenBefore;
		option = coopRowBefore;
		const char *row = menuPages[screen].row[option].name;
		if(!strcmp(row, "CO_SMS")) MouseSmoothingMenuNext();
		else CCoop::SettingsMenuPick(row);
		return;
	}
	if(hostChoice){
		if(screen == pageRow && coopScreenBefore == pageLoad){
			Log("[COOP] menu: HOST > NEW GAME");
			screen = pageLoad;
			GameMenuCoopStart(MenuHostLoads());
			return;
		}
		// no page (0): the picked slot loads. Its flags come up only later
		if(screen && screen != pageLoad && screen != pageLoadConfirm && screen != pageLoading && screen != pageLoadError && screen != pageLoadBad
			&& !MenuWantToRestart(menu) && !*(bool *)ADDR_b_FoundRecentSavedGameWantToLoad)
			MenuHostLoads();	// left without a pick
	}
	int pick = screen == pageHost ? 1 : screen == pageOnline ? 2 : screen == pageJoin ? 3 : screen == pageDisc ? 4 : screen == pageBug ? 5 : 0;
	if(!pick) return;
	screen = pageCoop;
	option = coopScreenBefore == pageCoop ? coopRowBefore : pick - 1;	// COOP_MENUSTART goes to the page itself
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
	if(mainMenu && pick < 3) OpenHostChoice(menu, pick);
	else if(mainMenu) GameMenuCoopStart(pick);
	else{
		CCoop::MenuKey(pick == 1 ? 8 : pick == 2 ? 10 : 9);
		*(bool *)EXE_AT(0x95CD6A) = true;	// CMenuManager::m_bShutDownFrontEndRequested: back to the game
	}
}
// The CO-OP page's rows (12 once, 10 now) and its sub-menus', started where the exe starts a page without a place of its own (40, 24 apart),
// put BACK under the title bar: start higher.
// The exe sets the first row's y just before its call to CFont::SetFontStyle, 13 dwords above the argument.
static const int coopPageTop = -12;
typedef void (__cdecl *SetFontStyleFn)(int);
static SetFontStyleFn menuFontStyle;
static void __cdecl
MenuPageStartHook(int style)
{
	int32 *volatile arg = (int32 *)&style;	// volatile: the compiler drops a write it knows is outside the argument
	int screen = MenuCurrScreen((void *)ADDR_FrontEndMenuManager);
	if(coopPage && (screen == pageCoop || screen == pageSets)) arg[13] = coopPageTop;
	menuFontStyle(style);
}

static MenuProcFn idleProcess;
typedef wchar *(__thiscall *TextGetFn)(void *, const char *);
static TextGetFn textGet;
// CText::Get: the page's rows
static wchar *__fastcall
TextGetHook(void *text, void *, const char *key)
{
	if(key && !strcmp(key, "CO_ONOF")){	// the CO-OP: ON/OFF row reads its state
		static wchar onOff[16];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::off ? "CO-OP: OFF" : "CO-OP: ON", onOff);
		return onOff;
	}
	if(key && !strcmp(key, "CO_FPS")){	// and the FRAME RATE row its rate
		static wchar fps[24];	// style-ok: function-static, the game keeps the returned text
		AsciiToUnicode(CCoop::FpsMenuText(), fps);
		return fps;
	}
	if(const char *t = !key ? nil : strcmp(key, "CO_SMS") ? CCoop::SettingsMenuText(key) : MouseSmoothingMenuText()){	// the sub-menus and their settings
		// the game keeps the returned text, and gets five other rows' before it draws the first
		static wchar sets[16][64];	// style-ok: function-static, see above
		static int at;	// style-ok: function-static, see above
		at = (at + 1) % ARRAY_SIZE(sets);
		AsciiToUnicode(t, sets[at]);
		return sets[at];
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
	menuOverWorld = false;	// no world runs behind the main menu
	CoopPageBeforeProcess(menu);
	if(!MenuTyping()) idleProcess(menu);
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
	else{
		coopScreenBefore = pageCoop;
		coopRowBefore = mode - 1;
		screen = mode == 1 ? pageHost : mode == 2 ? pageOnline : pageJoin;
		if(mode == 3) return true;	// the menu's next Process sees it
		CoopPageAfterProcess((void *)ADDR_FrontEndMenuManager, true);
		if(!hostChoice) return true;
		coopScreenBefore = pageLoad;	// then NEW GAME on the page HOST opened
		screen = pageRow;
		CoopPageAfterProcess((void *)ADDR_FrontEndMenuManager, true);
	}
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
		SetMenuRow(c, 0, "CO_HOST", pageHost);
		SetMenuRow(c, 1, "CO_ONLN", pageOnline);
		SetMenuRow(c, 2, "CO_JOIN", pageJoin);
		SetMenuRow(c, 3, "CO_DISC", pageDisc);
		int n = 4;
		if(!strcmp(p[pageSets].name, "FIL_FLT")){
			for(int i = 0; CCoop::SettingsPage(i); i++) SetMenuRow(c, n++, CCoop::SettingsPage(i), pageSets);
			FillSettingsPage(CCoop::SettingsPage(0), 4);
		}else{	// what has no key and no other way in
			for(const char *row : { "CO_SKIN", "CO_NAME", "CO_TAG", "CO_ONOF", "CO_PLRS", "CO_FPS", "CO_SREV" }) SetMenuRow(c, n++, row, pageRow);
			Log("[COOP] patch: the CO-OP sub-menus OFF: page 50 is not the original's (another mod changed it)");
		}
		SetMenuRow(c, n++, "CO_BUG", pageBug);
		SetMenuRow(c, n, "FEDS_TB", 0);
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
