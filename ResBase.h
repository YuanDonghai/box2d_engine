#pragma once
#include <iostream>
#include <windows.h>
#include <vector>
#include <utility>
#include <map>
#include <memory>
#include <string>
#include <d2d1.h>
#include <dwrite.h>
#include <wincodec.h> 
#include <box2d/box2d.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "windowscodecs.lib")

struct D2D_R
{
    ID2D1Factory* pD2DFactory;
    ID2D1HwndRenderTarget* pRenderTarget;
    ID2D1Bitmap* pBitmap;
    IWICImagingFactory* pWICFactory;
    IDWriteFactory* pDWriteFactory;
};

struct MultiTreeNode
{
    int value;
    std::vector<struct MultiTreeNode> children;
    std::wstring text;
};

enum RES_TYPE
{
    STATIC_TEXT,
    EDIT_TEXT,
    STATUS_BAR,
    TREE_LIST
};


class ResBase
{
public:
    ResBase();
    ResBase(int left, int top, int right, int bottom);
    ResBase(RECT rect);
    ~ResBase();

    void SetAreaRect(RECT rect);
    void MoveTo(POINT pt);
    int CheckPointIn(POINT pt);
    void EnableBorder();
    void DiableBorder();
    void SetBorder(float width = 2.0f, D2D1_COLOR_F border_color = D2D1::ColorF(D2D1::ColorF::Black), D2D1_COLOR_F fill_color = D2D1::ColorF(D2D1::ColorF::White));
    void SetColorAlpha(float alpha);
    void SetTextFont(std::wstring font, std::wstring locale, float size, D2D1_COLOR_F color);
    void SetTextAlignment(DWRITE_TEXT_ALIGNMENT alignment);
    void SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT alignment);

    virtual void SetText(std::wstring text);
    virtual void SetText(std::wstring text, int index);

    virtual void DrawRes(D2D_R d2d_src);
    virtual void DrawBorder(D2D_R d2d_src);
protected:
    enum RES_TYPE type;
    RECT rect;
    std::wstring text;

    bool enable_border = true;
    float border_width = 2.0f;
    D2D1_COLOR_F border_color = D2D1::ColorF(D2D1::ColorF::Black);
    D2D1_COLOR_F fill_color = D2D1::ColorF(D2D1::ColorF::White);

    std::wstring text_font = L"Arial";
    std::wstring text_locale = L"en-us";
    float text_size = 16.0f;
    D2D1_COLOR_F text_color = D2D1::ColorF(D2D1::ColorF::Black);
    DWRITE_TEXT_ALIGNMENT textAlignment = DWRITE_TEXT_ALIGNMENT_CENTER;
    DWRITE_PARAGRAPH_ALIGNMENT paragraphAlignment = DWRITE_PARAGRAPH_ALIGNMENT_CENTER;
};


class TextStatic : public ResBase
{
public:
    TextStatic(int left, int top, int right, int bottom) : ResBase(left, top, right, bottom) {}
    TextStatic(RECT rect) : ResBase(rect) {}
    void SetText(std::wstring text) override;
    void DrawRes(D2D_R d2d_src) override;
private:

};

class TextEdit : public ResBase
{
public:
    TextEdit(int left, int top, int right, int bottom) : ResBase(left, top, right, bottom) {}
    TextEdit(RECT rect) : ResBase(rect) {}
};

class StatusBar : public ResBase
{
public:
    StatusBar(int left, int top, int right, int bottom) : ResBase(left, top, right, bottom) {}
    StatusBar(RECT rect) : ResBase(rect) {}
    void SetText(std::wstring text, int index) override;
    void DrawRes(D2D_R d2d_src) override;
private:
    std::vector<std::wstring> status_multi_text;
};

class TreeList : public ResBase
{
public:
    TreeList(int left, int top, int right, int bottom) : ResBase(left, top, right, bottom) { TreeRoot.value = 0; TreeRoot.text = L"/"; }
    TreeList(RECT rect) : ResBase(rect) { TreeRoot.value = 0; TreeRoot.text = L"/"; }
    void DrawRes(D2D_R d2d_src) override;
    int PushDataToTreeE(int parent_id, int id, std::wstring c_text);
private:
    struct MultiTreeNode TreeRoot;

    int CheckID(int id, struct MultiTreeNode node);
    int PushDataToTree(int parent_id, int id, std::wstring c_text, struct MultiTreeNode* node);
    void DrawTreeValue(D2D_R d2d_src, struct MultiTreeNode node,int level=0);

    int draw_y = 0;
    int height_line = 30;
    int width_head = 10;

};




template<class T> void SafeRelease(T** ppT)
{
    if (*ppT)
    {
        (*ppT)->Release();
        *ppT = NULL;
    }
}

class D2D_ENGINE
{
public:
    D2D_ENGINE();
    ~D2D_ENGINE();
    HRESULT Initialize(HWND hWnd);
    void ResizeWindows(UINT width, UINT height);
    void MoveViewerCenter(POINT pt);

    int PushRes(enum RES_TYPE res_type, int id = 0, std::wstring name = L"", RECT rect = { 0, 0, 50, 50 });
    void FlushWhole();
    void FlushWholeBox2D(b2World* m_world, POINT pt, float scale, POINT dragging_p);
    ResBase* GetResP(int id);
    TreeList* GetTreeListP(int id);


    int GetPointOnSrcID(POINT pt);
private:

    D2D_R D2DSource;
    /*
    ID2D1Factory* pD2DFactory;
    ID2D1HwndRenderTarget* pRenderTarget;
    ID2D1Bitmap* pBitmap;
    IWICImagingFactory* pWICFactory;
    IDWriteFactory* pDWriteFactory;
    */
    D2D1_POINT_2F ViewCenter;
    D2D1_MATRIX_3X2_F originalTransform;

    int id_start = 1000;
    int id_end = 9999;
    std::map<std::unique_ptr<ResBase>, int> widgets;

    int AllocResID(int id = 0);
    int GetAvaliableID();
    int ChecKIDStatus(int id);

    void DrawB2DWorld(b2World* m_world, POINT pt, float scale, POINT dragging_p);
    D2D1_MATRIX_3X2_F ViewTranslation(D2D1_POINT_2F  NewFocusCenter, float scale, POINT dragging_p);
};

int CheckPointInRect(POINT pt, RECT rect);

void DrawText(D2D_R d2ds, std::wstring font, std::wstring localename, float fontsize, std::wstring text, D2D1_COLOR_F color, D2D1_RECT_F rect, DWRITE_TEXT_ALIGNMENT textAlignment = DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_PARAGRAPH_ALIGNMENT paragraphAlignment = DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
void DrawLine(D2D_R d2ds, const D2D1_POINT_2F startp, const D2D1_POINT_2F endp, const D2D1_COLOR_F color, float strokeWidth);
void DrawCircle(D2D_R d2ds, const b2Vec2& center, float radius, const b2Color& color);
void DrawCircle(D2D_R d2ds, const D2D1_POINT_2F center, float radius, const D2D1_COLOR_F color, float strokeWidth);
void DrawRectangle(D2D_R d2ds, const D2D1_RECT_F rect, const D2D1_COLOR_F color, const D2D1_COLOR_F fill_color, float strokeWidth);

