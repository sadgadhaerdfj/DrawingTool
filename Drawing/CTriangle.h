#pragma once
#include "CShape.h"
class CTriangle :
    public CShape
{
public:
	CTriangle();
	~CTriangle();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CTriangle(int width);
protected:
	int width;
	DECLARE_SERIAL(CTriangle); //声明类CSquare是支持序列化
};

