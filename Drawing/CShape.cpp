#include "pch.h"
#include "CShape.h"
CShape::CShape()
{
	BorderColor = RGB(0, 0, 0);//默认颜色黑色
	BorderType = 0;//默认实线
	BorderWidth = 1;//默认边界宽度1
	FillColor = RGB(200, 0, 0);//默认填充颜色为黑色
	FillType = HS_DIAGCROSS;//默认填充类型为水平和垂直方向以网格线作出阴影
}
CShape::~CShape()
{
}
void CShape::SetAttribute(int nX, int nY, COLORREF nBorderColor, int nBorderType, int nBorderWidth, COLORREF 						nFillColor, int nFillType)
{
	OrgX = nX;
	OrgY = nY;
	BorderColor = nBorderColor;
	BorderType = nBorderType;
	BorderWidth = nBorderWidth;
	FillColor = nFillColor;
	FillType = nFillType;
}