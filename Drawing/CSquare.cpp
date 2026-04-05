#include "pch.h"
#include "CSquare.h"

IMPLEMENT_SERIAL(CSquare, CObject, 1)

CSquare::CSquare()
{
	Type = (ElementType)0;
	width = 100;
}

CSquare::~CSquare()
{
}

void CSquare::Draw(CDC* pDC)
{
	//创建画笔及用来保存原画笔的指针
	CPen pen, * pOldPen;
	pen.CreatePen(BorderType, BorderWidth, BorderColor);
	pOldPen = (CPen*)pDC->SelectObject(&pen);

	//创建刷子及用来保存原刷子的指针
	CBrush brush, * pOldBrush;
	brush.CreateHatchBrush(FillType, FillColor);
	pOldBrush = (CBrush*)pDC->SelectObject(&brush);

	//绘制图形
	pDC->Rectangle(OrgX - width / 2, OrgY + width / 2, OrgX + width / 2, OrgY - width / 2);

	//使用当前画笔和刷子
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

bool CSquare::IsMatched(CPoint pnt)
{
	CRgn rgn;
	rgn.CreateRectRgn(OrgX - width / 2, OrgY - width / 2, OrgX + width / 2, OrgY + width / 2);
	BOOL flag = rgn.PtInRegion(pnt);
	if (flag)
		return true;
	else
		return false;
}
void CSquare::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		//保存文件
		ar << (WORD)Type;
		ar << OrgX << OrgY;
		ar << BorderColor << BorderType << BorderWidth;
		ar << FillColor << FillType;
		ar << width;
	}
	else
	{
		//读取文件
		WORD w;
		ar >> w;
		Type = (ElementType)w;
		ar >> OrgX >> OrgY;
		ar >> BorderColor >> BorderType >> BorderWidth;
		ar >> FillColor >> FillType;
		ar >> width;
	}
}

CSquare::CSquare(int width)
{
	Type = (ElementType)0;
	this->width = width;
}
