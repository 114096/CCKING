/* ui_util.h —— Win32 图形界面公共工具、布局常量与各视图接口（纯 C） */
#ifndef ENV_QUIZ_UI_UTIL_H
#define ENV_QUIZ_UI_UTIL_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <commctrl.h>
#include "data.h"

#define CLIENT_W   1180
#define CLIENT_H   760
#define HEADER_H   88
#define SIDEBAR_W  232
#define CONTENT_X  SIDEBAR_W
#define CONTENT_Y  HEADER_H
#define CONTENT_W  (CLIENT_W - SIDEBAR_W)
#define CONTENT_H  (CLIENT_H - HEADER_H - 34)

/* 【报告代码① 总体架构与接口设计】视图枚举与全局界面状态 */
enum {
    VIEW_EXAM = 0, VIEW_RANK, VIEW_WRONG, VIEW_SCORE,
    VIEW_QUESTIONS, VIEW_USERS, VIEW_HISTORY, VIEW_SETTINGS,
    VIEW_COUNT
};

#define ID_NAV_BASE      1000
#define ID_LOGOUT        1099
#define ID_TIMER_EXAM    1100

#define ID_EXAM_BASE     2000
#define ID_RANK_BASE     2100
#define ID_WRONG_BASE    2200
#define ID_SCORE_BASE    2300
#define ID_QUEST_BASE    2400
#define ID_USER_BASE     2500
#define ID_HIST_BASE     2600
#define ID_SET_BASE      2700
#define ID_LOGIN_BASE    2800
#define ID_QEDIT_BASE    2900

/* 赛博朋克霓虹配色 */
#define UI_RGB_BG        RGB(8, 10, 22)      /* 深空底色 */
#define UI_RGB_PANEL     RGB(13, 17, 36)     /* 侧栏/面板 */
#define UI_RGB_CARD      RGB(18, 24, 48)     /* 卡片/输入/表格底 */
#define UI_RGB_HEADER    RGB(10, 12, 30)     /* 顶栏 */
#define UI_RGB_CYAN      RGB(0, 240, 255)    /* 霓虹青 */
#define UI_RGB_MAGENTA   RGB(255, 42, 109)   /* 霓虹洋红 */
#define UI_RGB_PURPLE    RGB(176, 56, 255)   /* 霓虹紫 */
#define UI_RGB_TEXT      RGB(226, 234, 255)  /* 主文字 */
#define UI_RGB_MUTED     RGB(132, 150, 196)  /* 次要文字 */
#define UI_RGB_DANGER    RGB(255, 64, 112)   /* 警示/超时 */

typedef struct {
    HWND   hwndMain;
    HWND   hwndNav[VIEW_COUNT];
    HWND   hwndPanel[VIEW_COUNT];
    HWND   hwndUserLabel;
    HWND   hwndStatus;
    HFONT  hFont;
    HFONT  hFontBold;
    HFONT  hFontTitle;
    HFONT  hFontBig;
    HFONT  hFontSmall;
    HBRUSH hBrBg;
    HBRUSH hBrCard;
    HBRUSH hBrHeader;
    HBRUSH hBrSidebar;
    HBRUSH hBrAccent;
    User   currentUser;
    int    activeView;
    int    loggedIn;
} AppState;

extern AppState g_ui;

/* UTF-8 字符串转宽字符；内部环形缓冲，单次调用有效 */
const WCHAR *U8(const char *s);
const char  *U8F(const char *fmt, ...);   /* 格式化 UTF-8 窄字符串 */
const WCHAR *U8FW(const char *fmt, ...);  /* 格式化宽字符串，供 Win32 W API 使用 */
const char  *ToUtf8(const WCHAR *s);
void  UISetText(HWND h, const char *text);
void  UIMsgBox(HWND h, const char *text, const char *title, UINT flags);
HFONT UIFont(int pt, int bold);
void  UIDrawCyberButton(DRAWITEMSTRUCT *ds);
void  UIDrawGradientLine(HDC hdc, int x1, int y1, int x2, int y2,
                         COLORREF c1, COLORREF c2, int thickness);
void  UISetDarkTheme(HWND hwnd);
HWND  UIMakeControl(HWND parent, const char *cls, const char *text, DWORD style,
                    int x, int y, int w, int h, int id);
HWND  UIMakeButton(HWND parent, int id, const char *text,
                   int x, int y, int w, int h, DWORD extra);
HWND  UIMakeLabel(HWND parent, int id, const char *text,
                  int x, int y, int w, int h, DWORD extra);
HWND  UIMakeEdit(HWND parent, int id, const char *text,
                 int x, int y, int w, int h, DWORD extra);
HWND  UIMakeCombo(HWND parent, int id, int x, int y, int w, int h);
void  UIAddComboItems(HWND combo, const char *items[], int count);
void  UISetFontRecursive(HWND parent, HFONT font);
HWND  UIMakeListView(HWND parent, int id, int x, int y, int w, int h,
                     const char *headers[], const int widths[], int count);
void  UIClearListView(HWND lv);
void  UIAddListViewRow(HWND lv, int index, const char *cols[], int count);
int   UIGetListViewSelected(HWND lv);
void  UISetStatus(const char *text);
void  UIShowView(int view);
void  UIUpdateNav(void);
int   UIExamIsUrgent(void);
void  UIEnterMain(void);
void  UICloseLogin(void);
int   UIRunLogin(void);

/* 各视图初始化与消息处理 */
void UIInitExamPanel(HWND panel);
void UIInitRankPanel(HWND panel);
void UIInitWrongPanel(HWND panel);
void UIInitScorePanel(HWND panel);
/* 【报告代码③ 题库维护与答案规范化】题库管理 GUI 视图初始化/消息/刷新接口 */
void UIInitQuestionsPanel(HWND panel);
void UIInitUsersPanel(HWND panel);
void UIInitHistoryPanel(HWND panel);
/* 【报告代码④ 后台菜单与限时设置】系统设置 GUI 视图初始化/消息/刷新接口 */
void UIInitSettingsPanel(HWND panel);

int  UIHandleExamMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleRankMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleWrongMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleScoreMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleQuestionsMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleUsersMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleHistoryMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);
int  UIHandleSettingsMsg(HWND panel, UINT msg, WPARAM wp, LPARAM lp);

void UIRefreshExamView(void);
void UIRefreshRankView(void);
void UIRefreshWrongView(void);
void UIRefreshScoreView(void);
void UIRefreshQuestionsView(void);
void UIRefreshUsersView(void);
void UIRefreshHistoryView(void);
void UIRefreshSettingsView(void);
void UIRefreshView(int view);

#endif
