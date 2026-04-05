
// DrawingView.cpp: CDrawingView 类的实现
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以在实现预览、缩略图和搜索筛选器句柄的
// ATL 项目中进行定义，并允许与该项目共享文档代码。
#ifndef SHARED_HANDLERS
#include "Drawing.h"
#endif

#include "DrawingDoc.h"
#include "DrawingView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CDrawingView

IMPLEMENT_DYNCREATE(CDrawingView, CScrollView)

BEGIN_MESSAGE_MAP(CDrawingView, CScrollView)
	// 标准打印命令
	ON_COMMAND(ID_FILE_PRINT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, &CScrollView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_PREVIEW, &CScrollView::OnFilePrintPreview)
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_RBUTTONDBLCLK()
END_MESSAGE_MAP()

// CDrawingView 构造/析构

CDrawingView::CDrawingView() noexcept
{
	// TODO: 在此处添加构造代码

}

CDrawingView::~CDrawingView()
{
}

BOOL CDrawingView::PreCreateWindow(CREATESTRUCT& cs)
{
	// TODO: 在此处通过修改
	//  CREATESTRUCT cs 来修改窗口类或样式

	return CScrollView::PreCreateWindow(cs);
}

// CDrawingView 绘图

void CDrawingView::OnDraw(CDC* pDC)
{
	CDrawingDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (!pDoc)
		return;
	// TODO: 在此处为本机数据添加绘制代码
	for (int i = 0; i < pDoc->m_Elements.GetCount(); i++)
	{
		CShape* p = (CShape*)pDoc->m_Elements[i];
		p->Draw(pDC);
	}
}

void CDrawingView::OnInitialUpdate()
{
	CScrollView::OnInitialUpdate();

	CSize sizeTotal;
	// TODO: 计算此视图的合计大小
	sizeTotal.cx = sizeTotal.cy = 100;
	SetScrollSizes(MM_TEXT, sizeTotal);
}


// CDrawingView 打印

BOOL CDrawingView::OnPreparePrinting(CPrintInfo* pInfo)
{
	// 默认准备
	return DoPreparePrinting(pInfo);
}

void CDrawingView::OnBeginPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加额外的打印前进行的初始化过程
}

void CDrawingView::OnEndPrinting(CDC* /*pDC*/, CPrintInfo* /*pInfo*/)
{
	// TODO: 添加打印后进行的清理过程
}


// CDrawingView 诊断

#ifdef _DEBUG
void CDrawingView::AssertValid() const
{
	CScrollView::AssertValid();
}

void CDrawingView::Dump(CDumpContext& dc) const
{
	CScrollView::Dump(dc);
}

CDrawingDoc* CDrawingView::GetDocument() const // 非调试版本是内联的
{
	ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CDrawingDoc)));
	return (CDrawingDoc*)m_pDocument;
}
#endif //_DEBUG


// CDrawingView 消息处理程序


void CDrawingView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CDrawingDoc* pDoc = GetDocument();
	CClientDC	dc(this);
	CPoint pntLogical = point;
	OnPrepareDC(&dc);
	dc.DPtoLP(&pntLogical);//DP->LP进行转换 

	if ((nFlags & MK_CONTROL) == MK_CONTROL)//Ctrl键按下
	{
		CShapeDlg dlg;
		//记录鼠标按下的位置
		dlg.OrgX = pntLogical.x;
		dlg.OrgY = pntLogical.y;
		CShape* p = NULL;
		//焦点是否在确定键上，弹出对话框
		if (dlg.DoModal() == IDOK)
		{
			switch (dlg.ShapeTypeIndex)
			{
			case 0:
			{
				p = new CSquare(dlg.Width);
				break;
			}
			case 1:
			{
				p = new CRectangle(dlg.Width, dlg.Height);
				break;
			}
			case 2:
			{
				p = new CCircle(dlg.Width);
				break;
			}
			case 3:
			{
				p = new CEllipse(dlg.Width, dlg.Height);
				break;
			}
			case 4:
			{
				p = new CTriangle(dlg.Width);
				break;
			}
			case 5:
			{
				p = new CText(dlg.Width, dlg.Angle, dlg.Text);
				break;
			}

			}
			p->SetAttribute(dlg.OrgX, dlg.OrgY, dlg.LineColor, dlg.LineTypeIndex, dlg.LineWidth, dlg.FillColor, dlg.FillTypeIndex);
			pDoc->m_Elements.Add(p);
			Invalidate();//刷新窗口
		}
	}
	CScrollView::OnLButtonDown(nFlags, point);
}


void CDrawingView::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CDrawingDoc* pDoc = NULL;
	pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (pDoc == NULL)	return;
	if (pDoc->m_Elements.GetSize())
	{
		for (int i = pDoc->m_Elements.GetSize() - 1; i >= 0; i--)
		{
			CShape* p = NULL;
			if (((CShape*)pDoc->m_Elements[i])->IsMatched(point))
			{
				CShapeDlg Dlg;
				Dlg.OrgX = point.x;
				Dlg.OrgY = point.y;

				if (Dlg.DoModal() == IDOK)
				{

					switch (Dlg.ShapeTypeIndex)
					{
					case 0:
						p = new CSquare(Dlg.Width); break;
					case 1:
						p = new CRectangle(Dlg.Width, Dlg.Height); break;
					case 2:
						p = new CCircle(Dlg.Width); break;
					case 3:
						p = new CEllipse(Dlg.Width, Dlg.Height); break;
					case 4:
						p = new  CTriangle(Dlg.Width); break;
					case 5:
						p = new  CText(Dlg.Height, Dlg.Angle, Dlg.Text); break;
					}
					p->SetAttribute(Dlg.OrgX, Dlg.OrgY, Dlg.LineColor, Dlg.LineTypeIndex, Dlg.LineWidth, Dlg.FillColor, Dlg.FillTypeIndex);
					pDoc->m_Elements[i] = p;
					Invalidate(); break;
				}
			}
		}
	}
	CScrollView::OnLButtonDblClk(nFlags, point);
}


void CDrawingView::OnRButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 在此添加消息处理程序代码和/或调用默认值
	CDrawingDoc* pDoc = GetDocument();
	ASSERT_VALID(pDoc);
	if (pDoc == NULL)	return;
	if (pDoc->m_Elements.GetSize())
	{
		for (int i = pDoc->m_Elements.GetSize() - 1; i >= 0; i--)
		{
			if (((CShape*)pDoc->m_Elements[i])->IsMatched(point))
			{
				int value = AfxMessageBox(L"您确定要删除吗？", MB_OKCANCEL);
				if (value == IDOK)
					pDoc->m_Elements.RemoveAt(i);
				Invalidate();//刷新窗口
				break;
			}
		}
	}Invalidate();//刷新窗口
	CScrollView::OnRButtonDblClk(nFlags, point);
}
