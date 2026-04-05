#pragma once
#include "CShape.h"
class CRectangle :
    public CShape
{
public:
	CRectangle();
	~CRectangle();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CRectangle(int widt, int height);
protected:
	int width;
	int height;
	DECLARE_SERIAL(CRectangle); //声明类CSquare是支持序列化
};

