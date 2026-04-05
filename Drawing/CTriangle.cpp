#include "pch.h"
#include "CTriangle.h"
IMPLEMENT_SERIAL(CTriangle, CObject, 1)

CTriangle::CTriangle()
{
	Type = (ElementType)4;
	width = 100;
}

CTriangle::~CTriangle()
{
}

void CTriangle::Draw(CDC* pDC)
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
	POINT Polygon[3] = { {OrgX, OrgY + 2 * width / 3}, {OrgX - width / 2,OrgY + width / 3}, {OrgX + width / 2,OrgY + width / 3} };
	pDC->Polygon(Polygon, 3);

	//使用当前画笔和刷子
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);


}

bool CTriangle::IsMatched(CPoint pnt)
{
	if ((OrgX - width <= pnt.x && pnt.x <= OrgX + width) && (OrgY - ((sqrt(3) / 2) * width) <= pnt.y && pnt.y <= OrgY + (sqrt(3) / 2) * width))
		return true;
	else
		return false;
}

void CTriangle::Serialize(CArchive& ar)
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

CTriangle::CTriangle(int width)
{
	Type = (ElementType)4;
	this->width = width;
}
