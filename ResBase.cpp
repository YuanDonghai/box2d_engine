#include "ResBase.h"


ResBase::ResBase(/* args */)
{
}
ResBase::ResBase(int left, int top, int right, int bottom)
{
    rect.left = left;
    rect.top = top;
    rect.right = right;
    rect.bottom = bottom;

}
ResBase::ResBase(RECT rect)
{
    ResBase::rect = rect;
}

ResBase::~ResBase()
{
}

void ResBase::SetAreaRect(RECT rect)
{
    ResBase::rect = rect;
}

void ResBase::MoveTo(POINT pt)
{
    int i_width = rect.right - rect.left;
    int i_height = rect.bottom - rect.top;
    rect.left = pt.x;
    rect.right = pt.x + i_width;
    rect.top = pt.y;
    rect.bottom = pt.y + i_height;
}

int ResBase::CheckPointIn(POINT pt)
{
    return CheckPointInRect(pt, rect);
}

void ResBase::EnableBorder()
{
    enable_border = true;
}
void ResBase::DiableBorder()
{
    enable_border = false;
}
void ResBase::SetBorder(float width, D2D1_COLOR_F border_color, D2D1_COLOR_F fill_color)
{
    border_width = width;
    ResBase::border_color = border_color;
    ResBase::fill_color = fill_color;
}
void ResBase::SetColorAlpha(float alpha)
{
    fill_color.a = alpha;
}

void ResBase::SetTextFont(std::wstring font, std::wstring locale, float size, D2D1_COLOR_F color)
{
    text_font = font;
    text_locale = locale;
    text_size = size;
    text_color = color;
}

void ResBase::SetTextAlignment(DWRITE_TEXT_ALIGNMENT alignment)
{
    textAlignment = alignment;
}

void ResBase::SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT alignment)
{
    paragraphAlignment = alignment;
}

void ResBase::SetText(std::wstring text)
{
}
void ResBase::SetText(std::wstring text, int index)
{

}

void ResBase::DrawRes(D2D_R d2d_src)
{
    DrawBorder(d2d_src);
}

void ResBase::DrawBorder(D2D_R d2d_src)
{
    // draw border    
    if (enable_border)
    {
        DrawRectangle(d2d_src, D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom), border_color, fill_color, border_width);
    }
}

void TextStatic::SetText(std::wstring text)
{
    TextStatic::text = text;
}

void TextStatic::DrawRes(D2D_R d2d_src)
{
    ResBase::DrawRes(d2d_src);
    DrawText(d2d_src, text_font, text_locale, text_size, text.c_str(), text_color, D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom));

}


void StatusBar::SetText(std::wstring text, int index)
{
    if (index >= status_multi_text.size())
    {
        status_multi_text.push_back(text);
    }
    else
    {
        status_multi_text[index] = text;
    }

}
void StatusBar::DrawRes(D2D_R d2d_src)
{
    ResBase::DrawRes(d2d_src);
    int counts = status_multi_text.size();
    D2D1_POINT_2F p0, p1;
    D2D1_RECT_F s_rect;
    int s_width = 0;
    if (counts > 0)
    {
        s_width = (rect.right - rect.left) / counts;
    }

    // / D2D1::Point2F(positon.x, positon.y)
    // D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom)
    for (int i = 0;i < counts;i++)
    {
        p0 = D2D1::Point2F(rect.left + (i + 1) * s_width, rect.top);
        p1 = D2D1::Point2F(rect.left + (i + 1) * s_width, rect.bottom);
        s_rect = D2D1::RectF(rect.left + i * s_width, rect.top, rect.left + (i + 1) * s_width, rect.bottom);

        DrawLine(d2d_src, p0, p1, border_color, border_width);
        DrawText(d2d_src, text_font, text_locale, text_size, status_multi_text[i].c_str(), text_color, s_rect);
    }

}

void TreeList::DrawRes(D2D_R d2d_src)
{
    ResBase::DrawRes(d2d_src);
    // TreeRoot
    DrawTreeValue(d2d_src, TreeRoot);
    draw_y = 0;
}

int TreeList::PushDataToTreeE(int parent_id, int id, std::wstring c_text)
{
    return PushDataToTree(parent_id, id, c_text, &TreeRoot);
}

int TreeList::PushDataToTree(int parent_id, int id, std::wstring c_text, struct MultiTreeNode* node)
{
    int res = 0;
    if (node->value == parent_id)
    {

        int counts = node->children.size();
        for (int i = 0; i < counts; i++)
        {
            if (id == node->children[i].value)
            {
                node->children[i].text = c_text;
                return 1;
            }
        }
        struct MultiTreeNode t;
        t.value = id;
        t.text = c_text;
        node->children.push_back(t);
    }
    else
    {
        int counts = node->children.size();
        for (int i = 0; i < counts; i++)
        {
            if (1 == PushDataToTree(parent_id, id, c_text, &(node->children[i])))
            {
                return 1;
            }
        }
    }

}

int TreeList::CheckID(int id, struct MultiTreeNode node)
{
    if (node.value == id)
    {
        return 1;
    }
    else
    {
        int counts = node.children.size();
        for (int i = 0;i < counts;i++)
        {
            if (1 == CheckID(id, node.children[i]))
            {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

void TreeList::DrawTreeValue(D2D_R d2d_src, struct MultiTreeNode node,int level)
{
    // draw self
    D2D1_RECT_F s_rect;
    s_rect = D2D1::RectF(rect.left + level * width_head, rect.top + draw_y, rect.right+level * width_head, rect.top + draw_y + height_line);
    draw_y = draw_y + height_line;
    DrawText(d2d_src, text_font, text_locale, text_size, node.text.c_str(), text_color, s_rect, textAlignment, paragraphAlignment);

    int counts = node.children.size();
    
    for (int i = 0;i < counts;i++)
    {
        DrawTreeValue(d2d_src, node.children[i], level+1);
    }
   

}


D2D_ENGINE::D2D_ENGINE()
{
}

D2D_ENGINE::~D2D_ENGINE()
{
    SafeRelease(&(D2DSource.pD2DFactory));
    SafeRelease(&(D2DSource.pRenderTarget));
    SafeRelease(&(D2DSource.pBitmap));
}

HRESULT D2D_ENGINE::Initialize(HWND hWnd)
{
    HRESULT hr = S_OK;
    hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &(D2DSource.pD2DFactory));
    if (FAILED(hr)) return hr;
    hr = CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&(D2DSource.pWICFactory)));
    if (FAILED(hr)) return hr;

    hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&(D2DSource.pDWriteFactory)));

    RECT rc;
    GetClientRect(hWnd, &rc);
    D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);
    ViewCenter.x = (rc.right - rc.left) / 2;
    ViewCenter.y = (rc.bottom - rc.top) / 2;
    hr = D2DSource.pD2DFactory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(), D2D1::HwndRenderTargetProperties(hWnd, size), &(D2DSource.pRenderTarget));
    if (FAILED(hr)) return hr;

    D2DSource.pRenderTarget->GetTransform(&originalTransform);
    return hr;
}

void D2D_ENGINE::ResizeWindows(UINT width, UINT height)
{
    if (D2DSource.pRenderTarget)
    {
        if (width == 0 || height == 0) return;

        D2D1_SIZE_U size = D2D1::SizeU(width, height);
        D2DSource.pRenderTarget->Resize(size);
        ViewCenter.x = width / 2;
        ViewCenter.y = height / 2;
    }
}

void D2D_ENGINE::MoveViewerCenter(POINT pt)
{
    ViewCenter.x += pt.x;
    ViewCenter.y += pt.y;
}

int D2D_ENGINE::PushRes(enum RES_TYPE res_type, int id, std::wstring name, RECT rect)
{
    int idl_id = AllocResID(id);
    switch (res_type)
    {
    case STATIC_TEXT:
        widgets.emplace(std::make_unique<TextStatic>(rect), idl_id);
        break;
    case EDIT_TEXT:
        widgets.emplace(std::make_unique<TextEdit>(rect), idl_id);
        break;
    case STATUS_BAR:
        widgets.emplace(std::make_unique<StatusBar>(rect), idl_id);
        break;
    case TREE_LIST:
        widgets.emplace(std::make_unique<TreeList>(rect), idl_id);
        break;
    default:
        break;
    }
    return 0;
}

void D2D_ENGINE::FlushWhole()
{
    if (!D2DSource.pRenderTarget)
    {
        return;
    }
    D2DSource.pRenderTarget->BeginDraw();
    D2DSource.pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));


    for (const auto& pair : widgets) {
        const std::unique_ptr<ResBase>& ptr = pair.first;
        ptr->DrawRes(D2DSource);
    }
    D2DSource.pRenderTarget->EndDraw();
}

void D2D_ENGINE::FlushWholeBox2D(b2World* m_world, POINT pt, float scale, POINT dragging_p)
{
    D2DSource.pRenderTarget->BeginDraw();
    D2DSource.pRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));
    DrawB2DWorld(m_world, pt, scale, dragging_p);
    for (const auto& pair : widgets)
    {
        const std::unique_ptr<ResBase>& ptr = pair.first;
        ptr->DrawRes(D2DSource);
    }
    D2DSource.pRenderTarget->EndDraw();
}

void D2D_ENGINE::DrawB2DWorld(b2World* m_world, POINT pt, float scale, POINT dragging_p)
{
    b2Color color(1.0f, 0.0f, 0.0f);
    int body_counts = m_world->GetBodyCount();
    b2Body* body = m_world->GetBodyList();
    D2D1_MATRIX_3X2_F flipTransform = ViewTranslation(D2D1::Point2F(pt.x, pt.y), scale, dragging_p);
    D2DSource.pRenderTarget->SetTransform(flipTransform);
    while (body)
    {
        for (b2Fixture* fixture = body->GetFixtureList(); fixture != nullptr; fixture = fixture->GetNext())
        {
            b2Shape::Type shapeType = fixture->GetType();

            if (shapeType == b2Shape::e_circle)
            {
                b2CircleShape* circleShape = (b2CircleShape*)fixture->GetShape();
                float radius = circleShape->m_radius;
                //DrawCircle(D2DSource, body->GetPosition(), radius, color);
                b2Vec2 positon = body->GetPosition();
                DrawCircle(D2DSource, D2D1::Point2F(positon.x, positon.y), radius, D2D1::ColorF(D2D1::ColorF::Red), 1.0f);
            }
            else if (shapeType == b2Shape::e_polygon)
            {
                b2PolygonShape* polygonShape = (b2PolygonShape*)fixture->GetShape();
            }
        }
        body = body->GetNext();
    }
    D2DSource.pRenderTarget->SetTransform(&originalTransform);
}
D2D1_MATRIX_3X2_F D2D_ENGINE::ViewTranslation(D2D1_POINT_2F  NewFocusCenter, float scale, POINT dragging_p)
{
    D2D1_MATRIX_3X2_F flipTransform =
        D2D1::Matrix3x2F::Scale(scale, scale) *
        D2D1::Matrix3x2F::Scale(1.0f, -1.0f) *
        D2D1::Matrix3x2F::Translation((ViewCenter.x * scale) + NewFocusCenter.x * (1 - scale) + dragging_p.x, (ViewCenter.y * scale) + NewFocusCenter.y * (1 - scale) + dragging_p.y);

    return flipTransform;
}

ResBase* D2D_ENGINE::GetResP(int id)
{
    for (auto& pair : widgets) {  // 注意：用 auto& 避免拷贝
        if (pair.second == id) {
            return pair.first.get();  // 返回指针（可能为 nullptr）
        }
    }
    return nullptr;  // 可以合法返回 nullptr
}

TreeList* D2D_ENGINE::GetTreeListP(int id)
{
    for (auto& pair : widgets) {  // 注意：用 auto& 避免拷贝
        if (pair.second == id) {
            return (TreeList*)pair.first.get();  // 返回指针（可能为 nullptr）
        }
    }
    return nullptr;  // 可以合法返回 nullptr
}

int D2D_ENGINE::GetPointOnSrcID(POINT pt)
{
    for (const auto& pair : widgets)
    {
        const std::unique_ptr<ResBase>& ptr = pair.first;
        if (1 == ptr->CheckPointIn(pt))
        {
            return pair.second;
        }
    }
}

int D2D_ENGINE::AllocResID(int id)
{
    int id_a = 0;
    if (id == 0)//alloc new
    {
        id_a = GetAvaliableID();
    }
    else
    {
        if (id<id_start || id>id_end || 1 == ChecKIDStatus(id))
        {
            id_a = GetAvaliableID();
        }
        else
        {
            id_a = id;
        }
    }
    return id_a;
}

int D2D_ENGINE::GetAvaliableID()
{
    int id_matrix[9000];
    int i = 0;
    for (i = 0;i < 9000;i++)
    {
        id_matrix[i] = 0;
    }
    for (auto& pair : widgets)
    {
        if (pair.second > 999 && pair.second < 10000)
        {
            id_matrix[pair.second - 1000] = 1;
        }
    }
    for (i = 0;i < 9000;i++)
    {
        if (id_matrix[i] == 0)
        {
            return i + 1000;
        }
    }
    return 0;
}

int D2D_ENGINE::ChecKIDStatus(int id)
{
    for (auto& pair : widgets)
    {
        if (pair.second == id)
        {
            return 1;
        }
    }
    return 0;
}

int CheckPointInRect(POINT pt, RECT rect)
{
    if (pt.x > rect.left && pt.x < rect.right && pt.y >rect.top && pt.x < rect.bottom)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

void DrawText(D2D_R d2ds, std::wstring font, std::wstring localename, float fontsize, std::wstring text, D2D1_COLOR_F color, D2D1_RECT_F rect, DWRITE_TEXT_ALIGNMENT textAlignment, DWRITE_PARAGRAPH_ALIGNMENT paragraphAlignment)
{
    IDWriteTextFormat* pTextFormat;
    d2ds.pDWriteFactory->CreateTextFormat(
        font.c_str(), nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        fontsize, localename.c_str(), &pTextFormat
    );

    pTextFormat->SetTextAlignment(textAlignment);
    pTextFormat->SetParagraphAlignment(paragraphAlignment);

    ID2D1SolidColorBrush* pBrush;
    d2ds.pRenderTarget->CreateSolidColorBrush(color, &pBrush);
    d2ds.pRenderTarget->DrawText(text.c_str(), wcslen(text.c_str()), pTextFormat, rect, pBrush);
    pBrush->Release();
}

void DrawLine(D2D_R d2ds, const D2D1_POINT_2F startp, const D2D1_POINT_2F endp, const D2D1_COLOR_F color, float strokeWidth)
{
    ID2D1SolidColorBrush* pBrush = nullptr;
    HRESULT res = d2ds.pRenderTarget->CreateSolidColorBrush(color, &pBrush);
    d2ds.pRenderTarget->DrawLine(startp, endp, pBrush, strokeWidth);
    pBrush->Release();
}

void DrawCircle(D2D_R d2ds, const b2Vec2& center, float radius, const b2Color& color)
{
    ID2D1SolidColorBrush* pBrush = nullptr;
    HRESULT res = d2ds.pRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Red), &pBrush);
    D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F(center.x, center.y), radius, radius);
    d2ds.pRenderTarget->DrawEllipse(ellipse, pBrush, 2.0f);
    pBrush->Release();
}

void DrawCircle(D2D_R d2ds, const D2D1_POINT_2F center, float radius, const D2D1_COLOR_F color, float strokeWidth)
{
    ID2D1SolidColorBrush* pBrush = nullptr;
    HRESULT res = d2ds.pRenderTarget->CreateSolidColorBrush(color, &pBrush);
    D2D1_ELLIPSE ellipse = D2D1::Ellipse(center, radius, radius);
    d2ds.pRenderTarget->DrawEllipse(ellipse, pBrush, strokeWidth);
    pBrush->Release();
}

void DrawRectangle(D2D_R d2ds, const D2D1_RECT_F rect, const D2D1_COLOR_F color, const D2D1_COLOR_F fill_color, float strokeWidth)
{
    ID2D1SolidColorBrush* pBrush = nullptr;
    HRESULT res = d2ds.pRenderTarget->CreateSolidColorBrush(color, &pBrush);
    d2ds.pRenderTarget->DrawRectangle(&rect, pBrush, strokeWidth);
    pBrush->SetColor(fill_color);
    d2ds.pRenderTarget->FillRectangle(&rect, pBrush);
    pBrush->Release();
}
