#include "pch.h"
#include "CText.h"
IMPLEMENT_SERIAL(CText, CObject, 1)

CText::CText()
{
	Type = (ElementType)5;
}

CText::~CText()
{
}

void CText::Draw(CDC* pDC)
{

	CFont* pNewFont = new CFont;
	CFont* p01dFont;
	pNewFont->CreateFont(height, 20, angle, 0, 200, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"宋体");

	p01dFont = (CFont*)pDC->SelectObject(pNewFont);

	pDC->SetTextColor(RGB(0, 255, 0));
	pDC->TextOutW(OrgX, OrgY, text);

}

bool CText::IsMatched(CPoint pnt)
{
	if ((OrgX <= pnt.x) && (OrgY <= pnt.y))
		return true;
	else
		return false;
}

void CText::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		//保存文件
		ar << (WORD)Type;
		ar << OrgX << OrgY;
		ar << BorderColor << BorderType << BorderWidth;
		ar << FillColor << FillType;
		ar >> height;
		ar >> angle;
		ar >> text;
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
		ar >> height;
		ar >> angle;
		ar >> text;
	}
}

CText::CText(int height, int angle, CString text)
{
	Type = (ElementType)5;
	this->height = height;
	this->angle = angle;
	this->text = text;
}