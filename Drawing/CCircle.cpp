#include "pch.h"
#include "CCircle.h"
IMPLEMENT_SERIAL(CCircle, CObject, 1)

CCircle::CCircle()
{
	Type = (ElementType)2;
	radius = 100;
}

CCircle::~CCircle()
{
}

void CCircle::Draw(CDC* pDC)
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
	pDC->Ellipse(OrgX - radius, OrgY + radius, OrgX + radius, OrgY - radius);

	//使用当前画笔和刷子
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}

bool CCircle::IsMatched(CPoint pnt)
{
	if ((OrgX - radius <= pnt.x && pnt.x <= OrgX + radius) && (OrgY - radius <= pnt.y && pnt.y <= OrgY + radius))
		return true;
	else
		return false;
}
void CCircle::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		//保存文件
		ar << (WORD)Type;
		ar << OrgX << OrgY;
		ar << BorderColor << BorderType << BorderWidth;
		ar << FillColor << FillType;
		ar << radius;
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
		ar >> radius;
	}
}

CCircle::CCircle(int radius)
{
	Type = (ElementType)2;
	this->radius = radius;
}