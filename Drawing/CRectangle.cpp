#include "pch.h"
#include "CRectangle.h"
IMPLEMENT_SERIAL(CRectangle, CObject, 1)

CRectangle::CRectangle()
{
	Type = (ElementType)1;
	width = 100;
	height = 50;
}

CRectangle::~CRectangle()
{
}

void CRectangle::Draw(CDC* pDC)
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
	pDC->Rectangle(OrgX - width / 2, OrgY + height / 2, OrgX + width / 2, OrgY - height / 2);

	//使用当前画笔和刷子
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}


bool CRectangle::IsMatched(CPoint pnt)
{
	CRgn rgn;
	rgn.CreateRectRgn(OrgX - width / 2, OrgY - width / 2, OrgX + width / 2, OrgY + width / 2);
	BOOL flag = rgn.PtInRegion(pnt);
	if (flag)
		return true;
	else
		return false;
}


void CRectangle::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		//保存文件
		ar << (WORD)Type;
		ar << OrgX << OrgY;
		ar << BorderColor << BorderType << BorderWidth;
		ar << FillColor << FillType;
		ar << width;
		ar << height;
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
		ar >> height;
	}

}

CRectangle::CRectangle(int width, int height)
{
	Type = (ElementType)1;
	this->width = width;
	this->height = height;

}
