#pragma once
#include "CShape.h"
class CSquare :
    public CShape
{
public:
	CSquare();
	~CSquare();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CSquare(int widt);
protected:
	int width;
	DECLARE_SERIAL(CSquare); //声明类CSquare是支持序列化
};

