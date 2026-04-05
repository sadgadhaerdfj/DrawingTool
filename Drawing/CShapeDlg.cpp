// CShapeDlg.cpp: 实现文件
//

#include "pch.h"
#include "Drawing.h"
#include "afxdialogex.h"
#include "CShapeDlg.h"


// CShapeDlg 对话框

IMPLEMENT_DYNAMIC(CShapeDlg, CDialogEx)

CShapeDlg::CShapeDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SHAPE_DLG, pParent)
	, ShapeTypeIndex(0)
	, OrgX(0)
	, OrgY(0)
	, Width(0)
	, Height(0)
	, Text(_T(""))
	, Angle(0)
	, LineWidth(0)
	, LineTypeIndex(0)
	, FillTypeIndex(0)
{

}

CShapeDlg::~CShapeDlg()
{
}

void CShapeDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, ShapeType);
	DDX_CBIndex(pDX, IDC_COMBO1, ShapeTypeIndex);
	DDX_Text(pDX, IDC_EDIT1, OrgX);
	DDX_Text(pDX, IDC_EDIT2, OrgY);
	DDX_Text(pDX, IDC_EDIT3, Width);
	DDX_Text(pDX, IDC_EDIT4, Height);
	DDX_Text(pDX, IDC_EDIT6, Text);
	DDX_Text(pDX, IDC_EDIT5, Angle);
	DDX_Text(pDX, IDC_EDIT7, LineWidth);
	DDX_Control(pDX, IDC_LIST1, LineType);
	DDX_Control(pDX, IDC_LIST2, FillType);
	DDX_LBIndex(pDX, IDC_LIST1, LineTypeIndex);
	DDX_LBIndex(pDX, IDC_LIST2, FillTypeIndex);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON2, LineColorButton);
	DDX_Control(pDX, IDC_MFCCOLORBUTTON1, FillColorButton);
	DDX_Text(pDX, IDC_MFCCOLORBUTTON2, LineColor);
	DDX_Text(pDX, IDC_MFCCOLORBUTTON1, FillColor);
}


BEGIN_MESSAGE_MAP(CShapeDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_ACTIVATE()
	ON_BN_CLICKED(IDC_MFCCOLORBUTTON1, &CShapeDlg::OnBnClickedMfccolorbutton1)
	ON_BN_CLICKED(IDC_MFCCOLORBUTTON2, &CShapeDlg::OnBnClickedMfccolorbutton2)
END_MESSAGE_MAP()


// CShapeDlg 消息处理程序


BOOL CShapeDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  在此添加额外的初始化
	FillColorButton.SetColor(RGB(225, 225, 225));
	LineColorButton.SetColor(RGB(225, 225, 225));
	CComboBox* pComboBox = (CComboBox*)GetDlgItem(IDC_COMBO1);
	pComboBox->InsertString(0, L"正方形");
	pComboBox->InsertString(1, L"矩形");
	pComboBox->InsertString(2, L"圆形");
	pComboBox->InsertString(3, L"椭圆形");
	pComboBox->InsertString(4, L"正三角形");
	pComboBox->InsertString(5, L"文本");
	pComboBox->SetCurSel(0); // 第一个作默认

	// 初始化列表框中的内容
	CListBox* pListBox = (CListBox*)GetDlgItem(IDC_LIST1);
	pListBox->InsertString(0, L"实线画笔");
	pListBox->InsertString(1, L"虚线画笔");
	pListBox->InsertString(2, L"虚线点交替");
	pListBox->InsertString(3, L"点线画笔");
	pListBox->InsertString(4, L"虚线两点");
	pListBox->SetCurSel(0);


	pListBox = (CListBox*)GetDlgItem(IDC_LIST2);
	pListBox->InsertString(0, L"水平的阴影线");/* ----- */
	pListBox->InsertString(1, L"垂直的阴影线");/* ||||| */
	pListBox->InsertString(2, L"45度（从左到右）的向上阴影"); /* \\\\\ */
	pListBox->InsertString(3, L"45度（从左到右）的向下影线"); /* ///// */
	pListBox->InsertString(4, L"水平和垂直方向以网格线作出阴影");/* +++++ */
	pListBox->InsertString(5, L"45度的网格线阴影");/* xxxxx */
	pListBox->InsertString(12, L"实线画笔");
	pListBox->SetCurSel(0);

	LineWidth = 1;
	Angle = 0;
	Width = 200;
	Height = 300;
	Text = _T("请在这里输入文本!!!");
	

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 异常: OCX 属性页应返回 FALSE
}





void CShapeDlg::OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized)
{
	CDialogEx::OnActivate(nState, pWndOther, bMinimized);

	// TODO: 在此处添加消息处理程序代码
	if (nState == WA_ACTIVE) //窗口被激活
		UpdateData(FALSE);
	else
		UpdateData(TRUE);
}


void CShapeDlg::OnBnClickedMfccolorbutton1()
{
	// TODO: 在此添加控件通知处理程序代码
	FillColor = FillColorButton.GetColor();
	BYTE r = GetRValue(FillColor);
	BYTE g = GetGValue(FillColor);
	BYTE b = GetBValue(FillColor);

}


void CShapeDlg::OnBnClickedMfccolorbutton2()
{
	// TODO: 在此添加控件通知处理程序代码
	LineColor= LineColorButton.GetColor();
	BYTE r = GetRValue(LineColor);
	BYTE g = GetGValue(LineColor);
	BYTE b = GetBValue(LineColor);
}
