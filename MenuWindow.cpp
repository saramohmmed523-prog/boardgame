#define NOMINMAX
#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#include <algorithm>
#include <cwchar>
#include <memory>
#include <string>
#include <vector>
#include <array>
#include <cmath>
#include <cstdlib>
#include <ctime>

#pragma comment(lib, "gdiplus.lib")

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "SUS.h"
#include "FourInRow.h"
#include "5x5.h"
#include "Word.h"
#include "Misere_XO.h"
#include "Diamond_XO.h"
#include "TicTacToe4x4.h"
#include "Pyramid_XO.h"
#include "Numerical_XO.h"
#include "Infinity.h"
#include "Memory_XO.h"

using Gdiplus::Graphics;
using Gdiplus::GraphicsPath;
using Gdiplus::GraphicsState;
using Gdiplus::RectF;
using Gdiplus::PointF;
using Gdiplus::Color;
using Gdiplus::Pen;
using Gdiplus::Brush;
using Gdiplus::SolidBrush;
using Gdiplus::LinearGradientBrush;
using Gdiplus::LinearGradientModeForwardDiagonal;
using Gdiplus::Font;
using Gdiplus::FontFamily;
using Gdiplus::FontStyleBold;
using Gdiplus::FontStyleRegular;
using Gdiplus::UnitPixel;
using Gdiplus::StringFormat;
using Gdiplus::StringAlignment;
using Gdiplus::StringAlignmentCenter;
using Gdiplus::StringAlignmentNear;
using Gdiplus::LineCapRound;
using Gdiplus::FillModeWinding;
using Gdiplus::REAL;
using Gdiplus::Bitmap;
using Gdiplus::SmoothingModeAntiAlias;
using Gdiplus::TextRenderingHintAntiAlias;
using Gdiplus::GdiplusStartupInput;
using Gdiplus::GdiplusStartup;
using Gdiplus::GdiplusShutdown;

// ----------------------------- constants & data ------------------------------
static const int W = 1060, H = 870;
static const int NUM_GAMES = 12;
enum PType { HUMAN = 0, RANDOM = 1, SMART = 2 };
static const wchar_t* PTYPE_NAMES[3] = { L"Human", L"Random", L"Smart AI" };

struct GameInfo {
    const wchar_t* name;
    const wchar_t* tag;
    bool isGroupStyle;
    BYTE c1[3], c2[3];
    int iconStyle;
};

static const GameInfo GAMES[NUM_GAMES] = {
    { L"Classic 3 x 3 XO",        L"Demo",  false, {102,126,234}, {118, 75,162}, 13 },
    { L"SUS",                     L"Solo",  false, {255,154,139}, {255, 77,109}, 0  },
    { L"Four-in-a-row",           L"Solo",  false, {110,231,255}, { 37, 99,235}, 1  },
    { L"5 x 5 Tic-Tac-Toe",       L"Solo",  false, {255,226, 89}, {255,167, 81}, 2  },
    { L"Word Tic-Tac-Toe",        L"Solo",  false, {168,255,120}, { 43,182,115}, 3  },
    { L"Mis\u00E8re Tic-Tac-Toe", L"Solo",  false, {217,167,255}, {142, 61,240}, 4  },
    { L"Diamond Tic-Tac-Toe",     L"Solo",  false, {255,117,140}, {255,126,179}, 5  },
    { L"4 x 4 Tic-Tac-Toe",       L"Solo",  false, { 67,233,123}, { 56,249,215}, 6  },
    { L"Pyramid Tic-Tac-Toe",     L"Solo",  false, {251,194,235}, {161,140,209}, 7  },
    { L"Numerical Tic-Tac-Toe",   L"Group", true,  {246,211,101}, {253,160,133}, 8  },
    { L"Infinity Tic-Tac-Toe",    L"Group", true,  {137,247,254}, {102,166,255}, 10 },
    { L"Memory Tic-Tac-Toe",      L"Group", true,  {196,113,245}, {250,113,205}, 12 },
};

static const Color PINK(255, 255, 79, 123);
static const Color BLUE(255, 47, 155, 255);
static const Color YELLOW(255, 255, 210, 63);
static const Color DARK(255, 59, 42, 92);
static const Color GREEN(255, 34, 197, 94);

// ------------------------------- menu state ----------------------------------
static int   gHover = -1;
static int   gSelected = -1;
static PType gPlayer[2] = { HUMAN, SMART };
static float gScale = 1.0f;

// ------------------------------- arena state ---------------------------------
static bool  gInArena = false;
static int   gActiveGame = 0;
static int   gRows = 3, gCols = 3;
static int   gTurnIdx = 0;
static std::unique_ptr<bgf::GameEngine<char>> gCharEngine;
static std::unique_ptr<bgf::GameEngine<int>>  gIntEngine;

static bool  gHasSel = false;
static int   gSelR = -1, gSelC = -1;
static int   gChosenNum = 1;
static char  gChosenChar = 'A';
static int   gHoverCellR = -1, gHoverCellC = -1;

// Live scores & win highlight
static int   gScore1 = 0, gScore2 = 0;
static bool  gForceFinished = false;
static std::wstring gResultBanner = L"";
static int   gWinR1 = -1, gWinC1 = -1, gWinR2 = -1, gWinC2 = -1;

// ------------------------------- layout --------------------------------------
// 12 cards arranged cleanly: 5 + 5 + 2 cards + Players panel on bottom right!
static RectF CardRect(int i)  { return RectF(48.f + (i % 5) * 196.f, 150.f + (i / 5) * 232.f, 180.f, 216.f); }
static RectF PanelRect()      { return RectF(48.f + 2 * 196.f, 150.f + 2 * 232.f, 572.f, 216.f); }
static RectF SegRect(int p, int s) {
    RectF pr = PanelRect();
    return RectF(pr.X + 120.f + s * 140.f, pr.Y + 46.f + p * 52.f, 134.f, 40.f);
}
static RectF PlayRect()       { RectF pr = PanelRect(); return RectF(pr.X + 20.f, pr.Y + 154.f, pr.Width - 40.f, 46.f); }

static RectF BackBtnRect()    { return RectF(48.f, 36.f, 130.f, 46.f); }
static RectF RestartBtnRect() { return RectF(882.f, 36.f, 130.f, 46.f); }
static RectF ArenaBoardRect() { return RectF(230.f, 175.f, 600.f, 520.f); }

static RectF CellRect(int r, int c) {
   float cell = (gRows >= 7) ? 58.f : ((gRows >= 5 || gCols >= 6) ? 74.f : 112.f);
    float gap = 12.f;
    float bw = gCols * cell + (gCols - 1) * gap;
    float bh = gRows * cell + (gRows - 1) * gap;
    float sx = (W - bw) / 2.f;
    float sy = 190.f + (500.f - bh) / 2.f;
    return RectF(sx + c * (cell + gap), sy + r * (cell + gap), cell, cell);
}

static RectF ExtraBtnRect(int idx, int total) {
    if (total == 9) {
        float bw = 54.f, gap = 10.f;
        float sx = (W - (9 * bw + 8 * gap)) / 2.f;
        return RectF(sx + idx * (bw + gap), 735.f, bw, 48.f);
    } else {
        int r = idx / 13, c = idx % 13;
        float bw = 46.f, gap = 8.f;
        float sx = (W - (13 * bw + 12 * gap)) / 2.f;
        return RectF(sx + c * (bw + gap), 715.f + r * 54.f, bw, 44.f);
    }
}

static int HitTest(PointF pt, int& a, int& b) {
    if (!gInArena) {
        for (int i = 0; i < NUM_GAMES; ++i)
            if (CardRect(i).Contains(pt)) { a = i; return 1; }
        for (int p = 0; p < 2; ++p)
            for (int s = 0; s < 3; ++s)
                if (SegRect(p, s).Contains(pt)) { a = p; b = s; return 2; }
        if (PlayRect().Contains(pt)) return 3;
        return 0;
    } else {
        if (BackBtnRect().Contains(pt)) return 10;
        if (RestartBtnRect().Contains(pt)) return 11;
        for (int r = 0; r < gRows; ++r)
            for (int c = 0; c < gCols; ++c)
                if (CellRect(r, c).Contains(pt)) { a = r; b = c; return 12; }
        if (gActiveGame == 9) { // Numerical
            for (int i = 0; i < 9; ++i)
                if (ExtraBtnRect(i, 9).Contains(pt)) { a = i; return 13; }
        } else if (gActiveGame == 4) { // Word
            for (int i = 0; i < 26; ++i)
                if (ExtraBtnRect(i, 26).Contains(pt)) { a = i; return 13; }
        }
        return 0;
    }
}

// ------------------------------ drawing helpers ------------------------------
static void RoundPath(GraphicsPath& p, REAL x, REAL y, REAL w, REAL h, REAL r) {
    REAL d = r * 2;
    p.AddArc(x, y, d, d, 180, 90);
    p.AddArc(x + w - d, y, d, d, 270, 90);
    p.AddArc(x + w - d, y + h - d, d, d, 0, 90);
    p.AddArc(x, y + h - d, d, d, 90, 90);
    p.CloseFigure();
}
static void FillRound(Graphics& g, const Brush& b, REAL x, REAL y, REAL w, REAL h, REAL r) {
    GraphicsPath p; RoundPath(p, x, y, w, h, r); g.FillPath(&b, &p);
}
static void StrokeRound(Graphics& g, const Pen& pen, REAL x, REAL y, REAL w, REAL h, REAL r) {
    GraphicsPath p; RoundPath(p, x, y, w, h, r); g.DrawPath(&pen, &p);
}
static void Txt(Graphics& g, const wchar_t* s, REAL size, bool bold, Color c, RectF r,
                StringAlignment h = StringAlignmentCenter) {
    FontFamily ff(L"Segoe UI");
    Font f(&ff, size, bold ? FontStyleBold : FontStyleRegular, UnitPixel);
    StringFormat sf; sf.SetAlignment(h); sf.SetLineAlignment(StringAlignmentCenter);
    SolidBrush b(c);
    g.DrawString(s, -1, &f, r, &sf, &b);
}
static void MarkX(Graphics& g, REAL cx, REAL cy, REAL r, Color c) {
    Pen p(c, r * 0.65f); p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound);
    g.DrawLine(&p, cx - r, cy - r, cx + r, cy + r);
    g.DrawLine(&p, cx + r, cy - r, cx - r, cy + r);
}
static void MarkO(Graphics& g, REAL cx, REAL cy, REAL r, Color c) {
    Pen p(c, r * 0.55f);
    g.DrawEllipse(&p, cx - r, cy - r, 2 * r, 2 * r);
}
static void Mark(Graphics& g, wchar_t m, REAL cx, REAL cy, REAL cs, int alpha = 255) {
    if (m == L'X') MarkX(g, cx, cy, cs * 0.25f, Color(alpha, 255, 79, 123));
    else           MarkO(g, cx, cy, cs * 0.22f, Color(alpha, 47, 155, 255));
}
static void CellBox(Graphics& g, REAL x, REAL y, REAL s, Color fill = Color(242, 255, 255, 255)) {
    SolidBrush b(fill); FillRound(g, b, x, y, s, s, s * 0.2f);
}
static void Cells(Graphics& g, int rows, int cols, REAL x0, REAL y0, REAL cs, REAL gap = 0.09f) {
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            CellBox(g, x0 + c * cs + cs * gap / 2, y0 + r * cs + cs * gap / 2, cs * (1 - gap));
}
static REAL Ct(int i, REAL x0, REAL cs) { return x0 + cs * (i + 0.5f); }
static void Line(Graphics& g, REAL x1, REAL y1, REAL x2, REAL y2, Color c = YELLOW, REAL w = 4) {
    Pen p(c, w); p.SetStartCap(LineCapRound); p.SetEndCap(LineCapRound);
    g.DrawLine(&p, x1, y1, x2, y2);
}
static void Letter(Graphics& g, const wchar_t* t, REAL cx, REAL cy, REAL size, Color c) {
    Txt(g, t, size, true, c, RectF(cx - 20, cy - 20, 40, 40));
}

static void DrawIcon(Graphics& g, int style, REAL x, REAL y, REAL s) {
    GraphicsState st = g.Save();
    g.TranslateTransform(x, y);
    g.ScaleTransform(s / 120.f, s / 120.f);
    auto c3 = [](int i) { return Ct(i, 10, 33); };
    switch (style) {
    case 13: { // Classic 3x3 XO
        Cells(g, 3, 3, 10, 10, 33);
        Mark(g, L'X', c3(0), c3(0), 33); Mark(g, L'O', c3(1), c3(0), 33);
        Mark(g, L'X', c3(1), c3(1), 33); Mark(g, L'O', c3(0), c3(2), 33);
        Mark(g, L'X', c3(2), c3(2), 33);
        Line(g, c3(0), c3(0), c3(2), c3(2)); break; }
    case 0: {
        Cells(g, 3, 3, 10, 10, 33);
        const wchar_t* m[3] = { L"SSS", L"SUU", L"USS" };
        for (int i = 0; i < 3; ++i) for (int j = 0; j < 3; ++j) {
            wchar_t t[2] = { m[i][j], 0 };
            Letter(g, t, c3(j), c3(i), 24, m[i][j] == L'S' ? PINK : BLUE);
        }
        Line(g, c3(0), c3(0), c3(2), c3(2)); break; }
    case 1: {
        SolidBrush bb(Color(255, 37, 99, 235)); FillRound(g, bb, 6, 14, 108, 94, 10);
        SolidBrush hole(Color(255, 219, 234, 254));
        for (int i = 0; i < 6; ++i) for (int j = 0; j < 7; ++j)
            g.FillEllipse(&hole, Ct(j, 9, 14.5f) - 5.3f, Ct(i, 17, 14.5f) - 5.3f, 10.6f, 10.6f);
        struct D { int r, c; bool x; } d[] = { {5,3,1},{5,2,0},{4,3,1},{5,4,0},{3,3,1},{5,1,0} };
        for (auto& q : d) {
            SolidBrush b(q.x ? PINK : YELLOW);
            g.FillEllipse(&b, Ct(q.c, 9, 14.5f) - 5.3f, Ct(q.r, 17, 14.5f) - 5.3f, 10.6f, 10.6f);
        }
        break; }
    case 2: {
        Cells(g, 5, 5, 10, 10, 20);
        for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j)
            if ((i * 5 + j) % 3 != 2 && !(i == 0 && j == 4))
                Mark(g, (i + j) % 2 == 0 ? L'X' : L'O', Ct(j, 10, 20), Ct(i, 10, 20), 20);
        break; }
    case 3:
        Cells(g, 3, 3, 10, 10, 33);
        Letter(g, L"C", c3(0), c3(0), 26, DARK); Letter(g, L"A", c3(1), c3(1), 26, DARK);
        Letter(g, L"T", c3(2), c3(2), 26, DARK);
        Line(g, c3(0), c3(0), c3(2), c3(2)); break;
    case 4:
        Cells(g, 3, 3, 10, 10, 33);
        for (int i = 0; i < 3; ++i) Mark(g, L'O', c3(i), c3(i), 33);
        Line(g, c3(0), c3(0), c3(2), c3(2), PINK); break;
    case 5: {
        for (int r = 0; r < 5; ++r) for (int c = 0; c < 5; ++c)
            if (abs(r - 2) + abs(c - 2) <= 2) CellBox(g, 10.f + c * 20 + 0.9f, 10.f + r * 20 + 0.9f, 18.2f);
        struct M { int r, c; wchar_t p; } m[] = { {1,1,L'O'},{2,2,L'O'},{3,3,L'O'},{2,1,L'X'},{2,3,L'X'},{1,2,L'X'},{3,2,L'X'} };
        for (auto& q : m) Mark(g, q.p, Ct(q.c, 10, 20), Ct(q.r, 10, 20), 20);
        break; }
    case 6: {
        Cells(g, 4, 4, 10, 10, 25);
        const wchar_t* top = L"OXOX"; const wchar_t* bot = L"XOXO";
        for (int j = 0; j < 4; ++j) {
            Mark(g, top[j], Ct(j, 10, 25), Ct(0, 10, 25), 25);
            Mark(g, bot[j], Ct(j, 10, 25), Ct(3, 10, 25), 25);
        }
        Pen sel(YELLOW, 3); StrokeRound(g, sel, 36, 11, 23, 23, 6);
        SolidBrush dot(Color(255, 34, 197, 94)); g.FillEllipse(&dot, 43.5f, 43.5f, 8.f, 8.f);
        break; }
    case 7: {
        struct Row { int n; REAL x0, y0; } rows[] = { {1,50,22},{3,30,44},{5,10,66} };
        for (auto& r : rows) for (int i = 0; i < r.n; ++i) CellBox(g, r.x0 + i * 20 + 1, r.y0 + 1, 18);
        MarkO(g, 60, 32, 5, BLUE); MarkO(g, 40, 54, 5, BLUE); MarkO(g, 80, 54, 5, BLUE);
        for (int i = 0; i < 3; ++i) MarkX(g, 20.f + i * 20, 76, 5, PINK);
        Line(g, 15, 76, 65, 76); break; }
    case 8:
        Cells(g, 3, 3, 10, 10, 33);
        Letter(g, L"8", c3(0), c3(0), 24, BLUE); Letter(g, L"2", c3(1), c3(1), 24, BLUE);
        Letter(g, L"5", c3(2), c3(2), 24, PINK);
        Line(g, c3(0), c3(0), c3(2), c3(2)); break;
    case 10:
        Cells(g, 3, 3, 10, 10, 33);
        Mark(g, L'X', c3(0), c3(0), 33, 77);
        Mark(g, L'X', c3(1), c3(0), 33); Mark(g, L'O', c3(2), c3(0), 33);
        Mark(g, L'O', c3(0), c3(1), 33); Mark(g, L'O', c3(1), c3(1), 33);
        Mark(g, L'X', c3(0), c3(2), 33); break;
    case 12:
        Cells(g, 3, 3, 10, 10, 33);
        { int q[5][2] = { {0,1},{0,2},{1,1},{1,2},{2,0} };
          for (auto& o : q) Letter(g, L"?", c3(o[1]), c3(o[0]), 26, Color(255, 142, 61, 240)); }
        break;
    }
    g.Restore(st);
}

static void DrawCard(Graphics& g, int i, bool hover, bool selected) {
    RectF c = CardRect(i);
    if (hover) c.Y -= 4;
    for (int k = 3; k >= 1; --k) {
        SolidBrush sh(Color(14, 120, 80, 160));
        FillRound(g, sh, c.X - k * 2.f, c.Y + 4.f + k, c.Width + k * 4.f, c.Height + k * 2.f, 28.f + k);
    }
    SolidBrush white(Color(255, 255, 255, 255)); FillRound(g, white, c.X, c.Y, c.Width, c.Height, 28);
    if (selected) { Pen p(Color(255, 46, 230, 197), 4); StrokeRound(g, p, c.X, c.Y, c.Width, c.Height, 28); }

    const GameInfo& gi = GAMES[i];
    REAL tx = c.X + (c.Width - 112) / 2, ty = c.Y + 12;
    LinearGradientBrush tile(RectF(tx, ty, 112, 112), Color(255, gi.c1[0], gi.c1[1], gi.c1[2]),
                             Color(255, gi.c2[0], gi.c2[1], gi.c2[2]), LinearGradientModeForwardDiagonal);
    FillRound(g, tile, tx, ty, 112, 112, 16);
    DrawIcon(g, gi.iconStyle, tx + 6, ty + 6, 100);

    wchar_t label[64]; swprintf_s(label, L"%d. %s", i + 1, gi.name);
    Txt(g, label, 15, true, DARK, RectF(c.X + 6, c.Y + 128, c.Width - 12, 40));

    Color chip = (i == 0) ? Color(255, 224, 231, 255) : (gi.isGroupStyle ? Color(255, 255, 224, 138) : Color(255, 199, 240, 255));
    Color chipTx = (i == 0) ? Color(255, 55, 48, 163) : (gi.isGroupStyle ? Color(255, 90, 59, 0) : Color(255, 11, 74, 107));
    SolidBrush cb(chip); REAL cx = c.X + (c.Width - 68) / 2, cy = c.Y + 172;
    FillRound(g, cb, cx, cy, 68, 22, 11);
    Txt(g, gi.tag, 12, true, chipTx, RectF(cx, cy, 68, 22));
}

static void DrawPanel(Graphics& g) {
    RectF pr = PanelRect();
    SolidBrush bg(Color(255, 109, 75, 214)); FillRound(g, bg, pr.X, pr.Y, pr.Width, pr.Height, 28);
    Txt(g, L"Players", 18, true, Color(255, 255, 255, 255), RectF(pr.X + 20, pr.Y + 8, 200, 30), StringAlignmentNear);
    for (int p = 0; p < 2; ++p) {
        wchar_t l[16]; swprintf_s(l, L"Player %d", p + 1);
        RectF sr = SegRect(p, 0);
        Txt(g, l, 15, true, Color(255, 255, 255, 255), RectF(pr.X + 20, sr.Y, 90, sr.Height), StringAlignmentNear);
        SolidBrush track(Color(70, 255, 255, 255));
        FillRound(g, track, pr.X + 114, sr.Y - 2, 434, 44, 22);
        for (int s = 0; s < 3; ++s) {
            RectF r = SegRect(p, s); bool on = (gPlayer[p] == s);
            if (on) { SolidBrush w(Color(255, 255, 255, 255)); FillRound(g, w, r.X, r.Y, r.Width, r.Height, 20); }
            Txt(g, PTYPE_NAMES[s], 14, true, on ? DARK : Color(255, 255, 255, 255), r);
        }
    }
    RectF pl = PlayRect(); bool ready = gSelected >= 0;
    SolidBrush edge(ready ? Color(255, 21, 128, 61) : Color(255, 140, 140, 160));
    FillRound(g, edge, pl.X, pl.Y + 5, pl.Width, pl.Height, 14);
    SolidBrush face(ready ? Color(255, 34, 197, 94) : Color(255, 175, 175, 195));
    FillRound(g, face, pl.X, pl.Y, pl.Width, pl.Height, 14);
    Txt(g, ready ? L"\u25B6  PLAY" : L"Pick a game", 20, true, Color(255, 255, 255, 255), pl);
}

// ------------------------- Score & Win Line Helpers --------------------------
static int CountSUSLines(const std::vector<std::vector<char>>& m) {
    int cnt = 0;
    for (int i = 0; i < 3; ++i) {
        if (m[i][0] == 'S' && m[i][1] == 'U' && m[i][2] == 'S') cnt++;
        if (m[0][i] == 'S' && m[1][i] == 'U' && m[2][i] == 'S') cnt++;
    }
    if (m[0][0] == 'S' && m[1][1] == 'U' && m[2][2] == 'S') cnt++;
    if (m[0][2] == 'S' && m[1][1] == 'U' && m[2][0] == 'S') cnt++;
    return cnt;
}

static void UpdateScoresAndWinLines(int moverIdx, const std::vector<std::vector<char>>& prevMat) {
    if (!gCharEngine) return;
    auto mat = gCharEngine->get_board().get_display_matrix();

    if (gActiveGame == 1) { // SUS live score
        int before = CountSUSLines(prevMat);
        int after = CountSUSLines(mat);
        int gained = after - before;
        if (gained > 0) {
            if (moverIdx == 0) gScore1 += gained;
            else gScore2 += gained;
        }
        int filled = 0;
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                if (mat[r][c] == 'S' || mat[r][c] == 'U') filled++;

        if (filled == 9) {
            gForceFinished = true;
            wchar_t buf[128];
            if (gScore1 > gScore2)
                swprintf_s(buf, L"Player S Wins! (%d - %d)", gScore1, gScore2);
            else if (gScore2 > gScore1)
                swprintf_s(buf, L"Player U Wins! (%d - %d)", gScore2, gScore1);
            else
                swprintf_s(buf, L"It's a Draw! (%d - %d)", gScore1, gScore2);
            gResultBanner = buf;
        }
    } else if (gActiveGame == 3) { // 5x5 count 3-in-a-row
        auto count3 = [&](char sym) {
            int c = 0;
            for (int r = 0; r < 5; ++r)
                for (int col = 0; col <= 2; ++col)
                    if (mat[r][col] == sym && mat[r][col+1] == sym && mat[r][col+2] == sym) c++;
            for (int col = 0; col < 5; ++col)
                for (int r = 0; r <= 2; ++r)
                    if (mat[r][col] == sym && mat[r+1][col] == sym && mat[r+2][col] == sym) c++;
            for (int r = 0; r <= 2; ++r)
                for (int col = 0; col <= 2; ++col) {
                    if (mat[r][col] == sym && mat[r+1][col+1] == sym && mat[r+2][col+2] == sym) c++;
                    if (mat[r][col+2] == sym && mat[r+1][col+1] == sym && mat[r+2][col] == sym) c++;
                }
            return c;
        };
        gScore1 = count3('X');
        gScore2 = count3('O');
    }

    // Detect 3-in-a-row line highlight on 3x3 games (Classic XO, Misere, Infinity, Memory)
    if (gRows == 3 && gCols == 3 && (gActiveGame == 0 || gActiveGame == 5 || gActiveGame == 10 || gActiveGame == 11)) {
        for (int i = 0; i < 3; ++i) {
            if (mat[i][0] != ' ' && mat[i][0] != '.' && mat[i][0] == mat[i][1] && mat[i][1] == mat[i][2]) {
                gWinR1 = i; gWinC1 = 0; gWinR2 = i; gWinC2 = 2;
            }
            if (mat[0][i] != ' ' && mat[0][i] != '.' && mat[0][i] == mat[1][i] && mat[1][i] == mat[2][i]) {
                gWinR1 = 0; gWinC1 = i; gWinR2 = 2; gWinC2 = i;
            }
        }
        if (mat[0][0] != ' ' && mat[0][0] != '.' && mat[0][0] == mat[1][1] && mat[1][1] == mat[2][2]) {
            gWinR1 = 0; gWinC1 = 0; gWinR2 = 2; gWinC2 = 2;
        }
        if (mat[0][2] != ' ' && mat[0][2] != '.' && mat[0][2] == mat[1][1] && mat[1][1] == mat[2][0]) {
            gWinR1 = 0; gWinC1 = 2; gWinR2 = 2; gWinC2 = 0;
        }
    }
}

// ------------------------------- AI Engine Runner ----------------------------
static bool IsGameOver() {
    if (gForceFinished) return true;
    if (gActiveGame == 9) return gIntEngine && gIntEngine->get_status() != bgf::GameStatus::IN_PROGRESS;
    return gCharEngine && gCharEngine->get_status() != bgf::GameStatus::IN_PROGRESS;
}

static bool IsCurrentTurnAI() {
    if (IsGameOver()) return false;
    return gPlayer[gTurnIdx] != HUMAN;
}

static void CheckGameOver(HWND hwnd) {
    if (IsGameOver()) {
        KillTimer(hwnd, 1);
        if (gResultBanner.empty()) {
            std::string msg = (gActiveGame == 9) ? gIntEngine->get_status_message() : gCharEngine->get_status_message();
            gResultBanner = std::wstring(msg.begin(), msg.end());
        }
        InvalidateRect(hwnd, NULL, FALSE);
    }
}

static void ScheduleNextTurn(HWND hwnd) {
    if (IsGameOver()) {
        CheckGameOver(hwnd);
    } else if (IsCurrentTurnAI()) {
        SetTimer(hwnd, 1, 350, NULL);
    }
}

static void ExecuteAIMove(HWND hwnd) {
    KillTimer(hwnd, 1);
    if (!gInArena || IsGameOver() || !IsCurrentTurnAI()) return;

    PType aiMode = gPlayer[gTurnIdx];
    int moverIdx = gTurnIdx;
    bool moved = false;

    if (gActiveGame == 9 && gIntEngine) { // Numerical XO
        int sym = gIntEngine->get_current_player().get_symbol();
        auto mat = gIntEngine->get_board().get_display_matrix();
        bool used[10] = {false};
        std::vector<std::pair<int,int>> emptyCells;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                if (mat[r][c] == 0) emptyCells.push_back({r, c});
                else if (mat[r][c] >= 1 && mat[r][c] <= 9) used[mat[r][c]] = true;
            }
        }
        std::vector<int> availNums;
        for (int n = 1; n <= 9; ++n) {
            if (!used[n] && ((sym == 1 && n % 2 != 0) || (sym == 2 && n % 2 == 0)))
                availNums.push_back(n);
        }
        if (!emptyCells.empty() && !availNums.empty()) {
            if (aiMode == SMART) {
                for (auto& cell : emptyCells) {
                    for (int num : availNums) {
                        auto test = mat;
                        test[cell.first][cell.second] = num;
                        bool wins15 = false;
                        for (int i = 0; i < 3; ++i) {
                            if (test[i][0] && test[i][1] && test[i][2] && test[i][0]+test[i][1]+test[i][2]==15) wins15 = true;
                            if (test[0][i] && test[1][i] && test[2][i] && test[0][i]+test[1][i]+test[2][i]==15) wins15 = true;
                        }
                        if (test[0][0] && test[1][1] && test[2][2] && test[0][0]+test[1][1]+test[2][2]==15) wins15 = true;
                        if (test[0][2] && test[1][1] && test[2][0] && test[0][2]+test[1][1]+test[2][0]==15) wins15 = true;
                        if (wins15 && gIntEngine->submit_move(bgf::Move<int>(cell.first, cell.second, num))) {
                            moved = true; break;
                        }
                    }
                    if (moved) break;
                }
            }
            for (int tries = 0; tries < 60 && !moved; ++tries) {
                auto cell = emptyCells[rand() % emptyCells.size()];
                int num = availNums[rand() % availNums.size()];
                if (gIntEngine->submit_move(bgf::Move<int>(cell.first, cell.second, num))) {
                    moved = true;
                }
            }
            if (moved) {
                gTurnIdx = 1 - gTurnIdx;
                int nextSym = gIntEngine->get_current_player().get_symbol();
                gChosenNum = (nextSym == 1) ? 1 : 2;
            }
        }
    } else if (gCharEngine) {
        char sym = gCharEngine->get_current_player().get_symbol();
        auto prevMat = gCharEngine->get_board().get_display_matrix();

        if (gActiveGame == 7) { // 4x4 Sliding
            struct Slide { int fr, fc, tr, tc; };
            std::vector<Slide> slides;
            int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
            for (int r = 0; r < 4; ++r) {
                for (int c = 0; c < 4; ++c) {
                    if (prevMat[r][c] == sym) {
                        for (int d = 0; d < 4; ++d) {
                            int nr = r + dr[d], nc = c + dc[d];
                            if (nr >= 0 && nr < 4 && nc >= 0 && nc < 4 && prevMat[nr][nc] == ' ')
                                slides.push_back({r, c, nr, nc});
                        }
                    }
                }
            }
            if (!slides.empty()) {
                for (size_t i = 0; i < slides.size(); ++i) std::swap(slides[i], slides[rand() % slides.size()]);
                for (auto& s : slides) {
                    if (gCharEngine->submit_move(bgf::Move<char>(s.tr, s.tc, sym, s.fr, s.fc))) {
                        moved = true;
                        gTurnIdx = 1 - gTurnIdx;
                        break;
                    }
                }
            }
        } else {
            std::vector<std::pair<int,int>> candidates;
            for (int r = 0; r < gRows; ++r) {
                for (int c = 0; c < gCols; ++c) {
                    if (prevMat[r][c] == ' ' || prevMat[r][c] == '.')
                        candidates.push_back({r, c});
                }
            }
            if (!candidates.empty()) {
                for (size_t i = 0; i < candidates.size(); ++i)
                    std::swap(candidates[i], candidates[rand() % candidates.size()]);

                if (aiMode == SMART) {
                    if (gActiveGame == 1) { // SUS
                        int bestGain = -1;
                        std::pair<int,int> bestCell = candidates[0];
                        int baseSUS = CountSUSLines(prevMat);
                        for (auto& cell : candidates) {
                            auto test = prevMat;
                            test[cell.first][cell.second] = sym;
                            int gain = CountSUSLines(test) - baseSUS;
                            if (gain > bestGain) { bestGain = gain; bestCell = cell; }
                        }
                        candidates.insert(candidates.begin(), bestCell);
                    } else if (gActiveGame == 5) { // Misere
                        std::vector<std::pair<int,int>> safe;
                        for (auto& cell : candidates) {
                            auto t = prevMat; t[cell.first][cell.second] = sym;
                            bool loses = false;
                            for (int i = 0; i < 3; ++i) {
                                if (t[i][0]==sym && t[i][1]==sym && t[i][2]==sym) loses = true;
                                if (t[0][i]==sym && t[1][i]==sym && t[2][i]==sym) loses = true;
                            }
                            if (t[0][0]==sym && t[1][1]==sym && t[2][2]==sym) loses = true;
                            if (t[0][2]==sym && t[1][1]==sym && t[2][0]==sym) loses = true;
                            if (!loses) safe.push_back(cell);
                        }
                        if (!safe.empty()) candidates = safe;
                    } else if (gActiveGame != 4) { // Classic XO, Pyramid, etc.: win/block/center
                        char opp = (sym == 'X') ? 'O' : 'X';
                        auto check3 = [&](const std::vector<std::vector<char>>& b, char s) {
                            if (gRows != 3 || gCols != 3) return false;
                            for (int i = 0; i < 3; ++i) {
                                if (b[i][0]==s && b[i][1]==s && b[i][2]==s) return true;
                                if (b[0][i]==s && b[1][i]==s && b[2][i]==s) return true;
                            }
                            return (b[0][0]==s && b[1][1]==s && b[2][2]==s) || (b[0][2]==s && b[1][1]==s && b[2][0]==s);
                        };
                        bool prioritized = false;
                        // 1. Win now
                        for (size_t i = 0; i < candidates.size(); ++i) {
                            auto t = prevMat; t[candidates[i].first][candidates[i].second] = sym;
                            if (check3(t, sym)) { std::swap(candidates[0], candidates[i]); prioritized = true; break; }
                        }
                        // 2. Block opponent win
                        if (!prioritized) {
                            for (size_t i = 0; i < candidates.size(); ++i) {
                                auto t = prevMat; t[candidates[i].first][candidates[i].second] = opp;
                                if (check3(t, opp)) { std::swap(candidates[0], candidates[i]); prioritized = true; break; }
                            }
                        }
                        // 3. Center
                        if (!prioritized) {
                            for (size_t i = 0; i < candidates.size(); ++i) {
                                if (candidates[i].first == gRows / 2 && candidates[i].second == gCols / 2) {
                                    std::swap(candidates[0], candidates[i]); break;
                                }
                            }
                        }
                    }
                }

                for (auto& cell : candidates) {
                    char playSym = (gActiveGame == 4) ? (char)('A' + (rand() % 26)) : sym;
                    if (gCharEngine->submit_move(bgf::Move<char>(cell.first, cell.second, playSym))) {
                        moved = true;
                        gTurnIdx = 1 - gTurnIdx;
                        UpdateScoresAndWinLines(moverIdx, prevMat);
                        break;
                    }
                }
            }
        }
    }

    InvalidateRect(hwnd, NULL, FALSE);
    if (moved) ScheduleNextTurn(hwnd);
}

static void InitSelectedGame(HWND hwnd) {
    KillTimer(hwnd, 1);
    gHasSel = false; gSelR = gSelC = -1;
    gTurnIdx = 0;
    gScore1 = gScore2 = 0;
    gForceFinished = false;
    gResultBanner = L"";
    gWinR1 = gWinC1 = gWinR2 = gWinC2 = -1;
    gCharEngine.reset(); gIntEngine.reset();

    auto p1 = std::make_shared<bgf::Player<char>>(
        gPlayer[0] == HUMAN ? "Player X" : (gPlayer[0] == SMART ? "Smart AI (X)" : "Random AI (X)"),
        'X', bgf::PlayerType::HUMAN);

    auto p2 = std::make_shared<bgf::Player<char>>(
        gPlayer[1] == HUMAN ? "Player O" : (gPlayer[1] == SMART ? "Smart AI (O)" : "Random AI (O)"),
        'O', bgf::PlayerType::HUMAN);

    switch (gActiveGame) {
    case 0: // Classic 3x3 XO (from XO_Game.h)
        gRows = 3; gCols = 3;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<XOBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 1: // SUS
        gRows = 3; gCols = 3;
        p1 = std::make_shared<bgf::Player<char>>(gPlayer[0] == HUMAN ? "Player S" : "AI (S)", 'S', bgf::PlayerType::HUMAN);
        p2 = std::make_shared<bgf::Player<char>>(gPlayer[1] == HUMAN ? "Player U" : "AI (U)", 'U', bgf::PlayerType::HUMAN);
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<SUSBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 2: // Four-in-a-row
        gRows = 6; gCols = 7;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<fourinrowBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 3: // 5x5
        gRows = 5; gCols = 5;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<FiveByFiveBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 4: // Word
        gRows = 3; gCols = 3; gChosenChar = 'A';
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<WordBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 5: // Misere
        gRows = 3; gCols = 3;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<MisereBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 6: // Diamond
        gRows = 7; gCols = 7;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<DiamondBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 7: // 4x4
        gRows = 4; gCols = 4;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<Board4x4>(), std::array{p1, p2}, nullptr);
        break;
    case 8: // Pyramid
        gRows = 3; gCols = 5;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<PyramidBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 9: { // Numerical
        gRows = 3; gCols = 3; gChosenNum = 1;
        auto np1 = std::make_shared<bgf::Player<int>>(gPlayer[0] == HUMAN ? "Player Odd" : "AI Odd", 1, bgf::PlayerType::HUMAN);
        auto np2 = std::make_shared<bgf::Player<int>>(gPlayer[1] == HUMAN ? "Player Even" : "AI Even", 2, bgf::PlayerType::HUMAN);
        gIntEngine = std::make_unique<bgf::GameEngine<int>>(std::make_shared<NumericalXOBoard>(), std::array{np1, np2}, nullptr);
        break;
    }
    case 10: // Infinity
        gRows = 3; gCols = 3;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<InfinityBoard>(), std::array{p1, p2}, nullptr);
        break;
    case 11: // Memory
        gRows = 3; gCols = 3;
        gCharEngine = std::make_unique<bgf::GameEngine<char>>(std::make_shared<MemoryBoard>(), std::array{p1, p2}, nullptr);
        break;
    }

    InvalidateRect(hwnd, NULL, FALSE);
    ScheduleNextTurn(hwnd);
}

static void StartGame(HWND hwnd, int game, PType p1, PType p2) {
    gActiveGame = game;
    gInArena = true;
    InitSelectedGame(hwnd);
}

// ------------------------------ arena rendering ------------------------------
static void RenderArena(Graphics& g) {
    const GameInfo& gi = GAMES[gActiveGame];

    RectF bk = BackBtnRect();
    SolidBrush white(Color(255, 255, 255, 255));
    FillRound(g, white, bk.X, bk.Y, bk.Width, bk.Height, 16);
    Txt(g, L"\u2190  Menu", 16, true, DARK, bk);

    RectF rs = RestartBtnRect();
    SolidBrush purp(Color(255, 109, 75, 214));
    FillRound(g, purp, rs.X, rs.Y, rs.Width, rs.Height, 16);
    Txt(g, L"Restart", 16, true, Color(255, 255, 255, 255), rs);

    Txt(g, gi.name, 34, true, DARK, RectF(200, 30, 660, 44));

    if (gActiveGame == 1 || gActiveGame == 3) {
        wchar_t s1[48], s2[48];
        swprintf_s(s1, L"%s: %d", (gActiveGame == 1) ? L"Player S" : L"Player X", gScore1);
        swprintf_s(s2, L"%s: %d", (gActiveGame == 1) ? L"Player U" : L"Player O", gScore2);

        FillRound(g, white, 48, 92, 165, 40, 20);
        Txt(g, s1, 15, true, PINK, RectF(48, 92, 165, 40));

        FillRound(g, white, 847, 92, 165, 40, 20);
        Txt(g, s2, 15, true, BLUE, RectF(847, 92, 165, 40));
    }

    std::wstring turnText = L"Turn: ";
    if (IsGameOver()) {
        turnText = gResultBanner.empty() ? L"Match Finished!" : gResultBanner;
    } else if (gActiveGame == 9 && gIntEngine) {
        std::string nm = gIntEngine->get_current_player().get_name();
        turnText += std::wstring(nm.begin(), nm.end());
        if (IsCurrentTurnAI()) turnText += L"  (Thinking...)";
        else turnText += L"  (Number: " + std::to_wstring(gChosenNum) + L")";
    } else if (gCharEngine) {
        std::string nm = gCharEngine->get_current_player().get_name();
        turnText += std::wstring(nm.begin(), nm.end());
        if (IsCurrentTurnAI()) {
            turnText += L"  (Thinking...)";
        } else {
            if (gActiveGame == 4) turnText += std::wstring(L"  (Letter: ") + (wchar_t)gChosenChar + L")";
            if (gActiveGame == 7) turnText += gHasSel ? L"  -> Click destination" : L"  -> Click your piece";
        }
    }

    SolidBrush pillBg(IsGameOver() ? Color(255, 34, 197, 94) : Color(255, 255, 255, 255));
    FillRound(g, pillBg, 240, 92, 580, 40, 20);
    Txt(g, turnText.c_str(), 16, true, IsGameOver() ? Color(255, 255, 255, 255) : (IsCurrentTurnAI() ? PINK : DARK), RectF(240, 92, 580, 40));

    RectF br = ArenaBoardRect();
    for (int k = 3; k >= 1; --k) {
        SolidBrush sh(Color(12, 120, 80, 160));
        FillRound(g, sh, br.X - k * 2.f, br.Y + 4.f + k, br.Width + k * 4.f, br.Height + k * 2.f, 32.f + k);
    }
    FillRound(g, white, br.X, br.Y, br.Width, br.Height, 32);

    bool isNum = (gActiveGame == 9);
    auto cMat = (!isNum && gCharEngine) ? gCharEngine->get_board().get_display_matrix() : std::vector<std::vector<char>>{};
    auto iMat = (isNum && gIntEngine)   ? gIntEngine->get_board().get_display_matrix()  : std::vector<std::vector<int>>{};

    for (int r = 0; r < gRows; ++r) {
        for (int c = 0; c < gCols; ++c) {
            if (!isNum) {
                char ch = cMat[r][c];
                if (gActiveGame == 8 && ch == '#') continue; // Pyramid
                if (gActiveGame == 6 && (abs(r - 3) + abs(c - 3) > 3)) continue; // Diamond
            }

            RectF cr = CellRect(r, c);
            bool hovered = (!IsGameOver() && !IsCurrentTurnAI() && r == gHoverCellR && c == gHoverCellC);
            bool selected = (gHasSel && r == gSelR && c == gSelC);

            Color cellFill = selected ? Color(255, 255, 237, 179)
                           : (hovered ? Color(255, 232, 238, 255) : Color(255, 243, 240, 255));
            SolidBrush cellBr(cellFill);
            FillRound(g, cellBr, cr.X, cr.Y, cr.Width, cr.Height, 18);
            if (selected) {
                Pen selPen(YELLOW, 4);
                StrokeRound(g, selPen, cr.X, cr.Y, cr.Width, cr.Height, 18);
            }

            float cx = cr.X + cr.Width / 2.f, cy = cr.Y + cr.Height / 2.f;
            if (isNum) {
                int val = iMat[r][c];
                if (val != 0) {
                    wchar_t buf[8]; swprintf_s(buf, L"%d", val);
                    Txt(g, buf, 34, true, (val % 2 != 0) ? PINK : BLUE, cr);
                }
            } else {
                char ch = cMat[r][c];
                if (ch != ' ' && ch != '.') {
                    if (gActiveGame == 2 && (ch == 'X' || ch == 'O')) {
                        SolidBrush disc(ch == 'X' ? PINK : YELLOW);
                        g.FillEllipse(&disc, cr.X + 10.f, cr.Y + 10.f, cr.Width - 20.f, cr.Height - 20.f);
                    } else if (ch == 'X') {
                        MarkX(g, cx, cy, cr.Width * 0.25f, PINK);
                    } else if (ch == 'O') {
                        MarkO(g, cx, cy, cr.Width * 0.23f, BLUE);
                    } else {
                        wchar_t buf[2] = { (wchar_t)ch, 0 };
                        Color col = (ch == 'S') ? PINK : (ch == 'U' ? BLUE : DARK);
                        Txt(g, buf, 34, true, col, cr);
                    }
                }
            }
        }
    }

    if (gWinR1 != -1) {
        RectF c1 = CellRect(gWinR1, gWinC1);
        RectF c2 = CellRect(gWinR2, gWinC2);
        Line(g, c1.X + c1.Width / 2.f, c1.Y + c1.Height / 2.f,
                c2.X + c2.Width / 2.f, c2.Y + c2.Height / 2.f, YELLOW, 8.f);
    }

    if (IsGameOver()) {
        RectF againBtn(415.f, 730.f, 230.f, 52.f);
        SolidBrush edge(Color(255, 21, 128, 61));
        FillRound(g, edge, againBtn.X, againBtn.Y + 5, againBtn.Width, againBtn.Height, 16);
        SolidBrush face(GREEN);
        FillRound(g, face, againBtn.X, againBtn.Y, againBtn.Width, againBtn.Height, 16);
        Txt(g, L"\u21BB  Play Again", 18, true, Color(255, 255, 255, 255), againBtn);
    } else if (gActiveGame == 9 && gIntEngine) {
        int sym = gIntEngine->get_current_player().get_symbol();
        for (int i = 0; i < 9; ++i) {
            int num = i + 1;
            bool ok = !IsCurrentTurnAI() && ((sym == 1 && num % 2 != 0) || (sym == 2 && num % 2 == 0));
            bool chosen = (num == gChosenNum);
            RectF er = ExtraBtnRect(i, 9);
            Color bgCol = chosen ? Color(255, 109, 75, 214) : (ok ? Color(255, 255, 255, 255) : Color(120, 255, 255, 255));
            SolidBrush eb(bgCol);
            FillRound(g, eb, er.X, er.Y, er.Width, er.Height, 12);
            wchar_t b[4]; swprintf_s(b, L"%d", num);
            Txt(g, b, 18, true, chosen ? Color(255, 255, 255, 255) : (ok ? DARK : Color(120, 59, 42, 92)), er);
        }
    } else if (gActiveGame == 4) {
        for (int i = 0; i < 26; ++i) {
            char ch = (char)('A' + i);
            bool chosen = (ch == gChosenChar);
            RectF er = ExtraBtnRect(i, 26);
            SolidBrush eb(chosen ? Color(255, 109, 75, 214) : Color(255, 255, 255, 255));
            FillRound(g, eb, er.X, er.Y, er.Width, er.Height, 10);
            wchar_t b[2] = { (wchar_t)ch, 0 };
            Txt(g, b, 16, true, chosen ? Color(255, 255, 255, 255) : DARK, er);
        }
    }
}

static void Render(Graphics& g) {
    LinearGradientBrush bg(RectF(0, 0, (REAL)W, (REAL)H), Color(255, 255, 241, 224),
                           Color(255, 230, 220, 255), 60.f, FALSE);
    g.FillRectangle(&bg, 0, 0, W, H);

    if (gInArena) {
        RenderArena(g);
        return;
    }

    SolidBrush logo(Color(255, 255, 255, 255)); FillRound(g, logo, 42, 42, 64, 64, 16);
    MarkX(g, 42 + 21.f, 42 + 21.f, 8, PINK); MarkO(g, 42 + 43.f, 42 + 43.f, 8, BLUE);
    Txt(g, L"Tic-Tac-Toe Caf\u00E9", 42, true, DARK, RectF(124, 38, 800, 56), StringAlignmentNear);
    Txt(g, L"12 games \u00B7 play with a friend or the computer", 17, false, DARK,
        RectF(126, 92, 800, 26), StringAlignmentNear);

    for (int i = 0; i < NUM_GAMES; ++i) DrawCard(g, i, i == gHover, i == gSelected);
    DrawPanel(g);
}

// ------------------------------ window procedure -----------------------------
static PointF ToDesign(int x, int y) { return PointF(x / gScale, y / gScale); }

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    int a = -1, b = -1;
    switch (msg) {
    case WM_ERASEBKGND: return 1;

    case WM_TIMER:
        if (wp == 1) ExecuteAIMove(hwnd);
        return 0;

    case WM_PAINT: {
        PAINTSTRUCT ps; HDC hdc = BeginPaint(hwnd, &ps);
        int cw = (int)(W * gScale), ch = (int)(H * gScale);
        Bitmap buffer(cw, ch);
        Graphics g(&buffer);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);
        g.ScaleTransform(gScale, gScale);
        Render(g);
        Graphics screen(hdc);
        screen.DrawImage(&buffer, 0, 0);
        EndPaint(hwnd, &ps);
        return 0; }

    case WM_MOUSEMOVE: {
        int zone = HitTest(ToDesign(GET_X_LPARAM(lp), GET_Y_LPARAM(lp)), a, b);
        if (!gInArena) {
            int nh = (zone == 1) ? a : -1;
            if (nh != gHover) { gHover = nh; InvalidateRect(hwnd, NULL, FALSE); }
        } else {
            int nr = (zone == 12) ? a : -1, nc = (zone == 12) ? b : -1;
            if (nr != gHoverCellR || nc != gHoverCellC) {
                gHoverCellR = nr; gHoverCellC = nc;
                InvalidateRect(hwnd, NULL, FALSE);
            }
        }
        return 0; }

    case WM_SETCURSOR:
        if (LOWORD(lp) == HTCLIENT) {
            POINT p; GetCursorPos(&p); ScreenToClient(hwnd, &p);
            PointF pt = ToDesign(p.x, p.y);
            if (HitTest(pt, a, b) != 0 || (gInArena && IsGameOver() && RectF(415.f, 730.f, 230.f, 52.f).Contains(pt))) {
                SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE;
            }
        }
        break;

    case WM_LBUTTONDOWN: {
        PointF pt = ToDesign(GET_X_LPARAM(lp), GET_Y_LPARAM(lp));
        int zone = HitTest(pt, a, b);
        if (!gInArena) {
            if (zone == 1)      gSelected = a;
            else if (zone == 2) gPlayer[a] = (PType)b;
            else if (zone == 3 && gSelected >= 0) StartGame(hwnd, gSelected, gPlayer[0], gPlayer[1]);
        } else {
            if (zone == 10) { KillTimer(hwnd, 1); gInArena = false; }
            else if (zone == 11 || (IsGameOver() && RectF(415.f, 730.f, 230.f, 52.f).Contains(pt))) {
                InitSelectedGame(hwnd);
            }
            else if (!IsCurrentTurnAI() && !IsGameOver()) {
                if (zone == 13) {
                    if (gActiveGame == 9) gChosenNum = a + 1;
                    if (gActiveGame == 4) gChosenChar = (char)('A' + a);
                } else if (zone == 12) {
                    int r = a, c = b;
                    int moverIdx = gTurnIdx;
                    if (gActiveGame == 9 && gIntEngine) {
                        if (gIntEngine->submit_move(bgf::Move<int>(r, c, gChosenNum))) {
                            gTurnIdx = 1 - gTurnIdx;
                            int ns = gIntEngine->get_current_player().get_symbol();
                            gChosenNum = (ns == 1) ? 1 : 2;
                            ScheduleNextTurn(hwnd);
                        }
                    } else if (gCharEngine) {
                        auto prevMat = gCharEngine->get_board().get_display_matrix();
                        char sym = gCharEngine->get_current_player().get_symbol();
                        if (gActiveGame == 4) sym = gChosenChar;
                        if (gActiveGame == 7) {
                            if (!gHasSel) {
                                if (prevMat[r][c] == sym) { gHasSel = true; gSelR = r; gSelC = c; }
                            } else {
                                if (r == gSelR && c == gSelC) gHasSel = false;
                                else if (prevMat[r][c] == sym) { gSelR = r; gSelC = c; }
                                else if (gCharEngine->submit_move(bgf::Move<char>(r, c, sym, gSelR, gSelC))) {
                                    gHasSel = false;
                                    gTurnIdx = 1 - gTurnIdx;
                                    UpdateScoresAndWinLines(moverIdx, prevMat);
                                    ScheduleNextTurn(hwnd);
                                }
                            }
                        } else {
                            if (gCharEngine->submit_move(bgf::Move<char>(r, c, sym))) {
                                gTurnIdx = 1 - gTurnIdx;
                                UpdateScoresAndWinLines(moverIdx, prevMat);
                                ScheduleNextTurn(hwnd);
                            }
                        }
                    }
                }
            }
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0; }

    case WM_DESTROY: KillTimer(hwnd, 1); PostQuitMessage(0); return 0;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

// --------------------------------- entry point -------------------------------
int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nShow) {
    srand((unsigned int)time(NULL));
    SetProcessDPIAware();
    ULONG_PTR token; GdiplusStartupInput in;
    GdiplusStartup(&token, &in, NULL);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc; wc.hInstance = hInst; wc.lpszClassName = L"GameMenu";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassW(&wc);

    int screenH = GetSystemMetrics(SM_CYSCREEN);
    gScale = std::min(1.0f, (screenH - 120) / (float)H);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rc = { 0, 0, (LONG)(W * gScale), (LONG)(H * gScale) };
    AdjustWindowRect(&rc, style, FALSE);
    HWND hwnd = CreateWindowW(L"GameMenu", L"Board Game Suite - Tic-Tac-Toe Cafe", style, CW_USEDEFAULT, CW_USEDEFAULT,
                              rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, nShow);

    MSG m;
    while (GetMessage(&m, NULL, 0, 0)) { TranslateMessage(&m); DispatchMessage(&m); }
    GdiplusShutdown(token);
    return 0;
}