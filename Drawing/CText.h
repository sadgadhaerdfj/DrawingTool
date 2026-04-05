#pragma once
#include "CShape.h"
class CText :
    public CShape
{
public:
	CText();
	~CText();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CText(int height, int angle, CString text);
protected:
	CString text;
	int angle;
	int height;
	DECLARE_SERIAL(CText); //声明类CSquare是支持序列化
};

