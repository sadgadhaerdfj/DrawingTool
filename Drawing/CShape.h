#pragma once
#include <afx.h>
enum ElementType { NOTSET, SQUARE, RECTANGLE, CIRCLE, ELLIPSE, TRIANGLE, TEXT };
class CShape :
	public CObject
{
public:
	CShape();
	virtual ~CShape();
	virtual void Draw(CDC* pDC) = 0;//绘制图元
	virtual bool IsMatched(CPoint pnt) = 0;//判断点是否落在图形内部
	virtual void Serialize(CArchive& ar) = 0;//序列化函数
	void SetAttribute(int nX, int nY, COLORREF nBoderColor, int nBorderType, int nBorderWidth, COLORREF 						nFillColor, int nFillType);//改变图形属性表函数
public:
	ElementType Type;//图元类型
	int OrgX;//原点坐标X
	int OrgY;//原点坐标Y

	COLORREF BorderColor;//边框颜色
	int BorderType;//边界线型--实线、虚线、虚点线等
	int BorderWidth;//边界宽度

	COLORREF FillColor;//填充颜色
	int FillType;//填充类型--实心、双对角、十字交叉等
};