#pragma once
#include "CShape.h"
class CCircle :
    public CShape
{
public:
	CCircle();
	~CCircle();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CCircle(int radius);
protected:
	int radius;
	DECLARE_SERIAL(CCircle); //声明类CSquare是支持序列化

};

