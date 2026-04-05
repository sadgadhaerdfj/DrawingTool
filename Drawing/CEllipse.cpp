#include "pch.h"
#include "CEllipse.h"
IMPLEMENT_SERIAL(CEllipse, CObject, 1)

CEllipse::CEllipse()
{
	Type = (ElementType)3;
	width = 100;
	height = 50;

}

CEllipse::~CEllipse()
{
}

void CEllipse::Draw(CDC* pDC)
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
	pDC->Ellipse(OrgX - width / 2, OrgY + height / 2, OrgX + width / 2, OrgY - height / 2);

	//使用当前画笔和刷子
	pDC->SelectObject(pOldPen);
	pDC->SelectObject(pOldBrush);
}


bool CEllipse::IsMatched(CPoint pnt)
{
	if ((OrgX - width / 2 <= pnt.x && pnt.x <= OrgX + width / 2) && (OrgY - height / 2 <= pnt.y && pnt.y <= OrgY + height / 2))
		return true;
	else
		return false;
}


void CEllipse::Serialize(CArchive& ar)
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

CEllipse::CEllipse(int width, int height)
{
	Type = (ElementType)3;
	this->width = width;
	this->height = height;
}
