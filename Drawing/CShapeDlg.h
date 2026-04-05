#pragma once
#include "afxdialogex.h"


// CShapeDlg 对话框

class CShapeDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CShapeDlg)

public:
	CShapeDlg(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CShapeDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SHAPE_DLG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
public:
	CComboBox ShapeType;
	int ShapeTypeIndex;

	virtual BOOL OnInitDialog();

	int OrgX;
	int OrgY;
	int Width;
	int Height;

	CString Text;
	int Angle;
	int LineWidth;

	CListBox LineType;
	CListBox FillType;
	int LineTypeIndex;
	int FillTypeIndex;

	CMFCColorButton LineColorButton;
	CMFCColorButton FillColorButton;
	COLORREF LineColor;
	COLORREF FillColor;
	
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnBnClickedMfccolorbutton1();
	afx_msg void OnBnClickedMfccolorbutton2();
};
