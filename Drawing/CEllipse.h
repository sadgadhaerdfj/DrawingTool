#pragma once
#include "CShape.h"
class CEllipse :
    public CShape
{
public:
	CEllipse();
	~CEllipse();
	void Draw(CDC* pDC);
	bool IsMatched(CPoint pnt);
	void Serialize(CArchive& ar);
	CEllipse(int widt, int height);
protected:
	int width;
	int height;
	DECLARE_SERIAL(CEllipse); //声明类CSquare是支持序列化
};

