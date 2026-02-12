// CMyInputDialog1.cpp: 实现文件
//

#include "pch.h"
#include "MFCApplication1.h"
#include "afxdialogex.h"
#include "CMyInputDialog.h"


// CMyInputDialog1 对话框

IMPLEMENT_DYNAMIC(CMyInputDialog1, CDialogEx)

CMyInputDialog1::CMyInputDialog1(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MY_INPUT_DIALOG, pParent)
{
#ifndef _WIN32_WCE
	EnableActiveAccessibility();
#endif

	EnableAutomation();

}

CMyInputDialog1::~CMyInputDialog1()
{
}

void CMyInputDialog1::OnFinalRelease()
{
	// 释放了对自动化对象的最后一个引用后，将调用
	// OnFinalRelease。  基类将自动
	// 删除该对象。  在调用该基类之前，请添加您的
	// 对象所需的附加清理代码。

	CDialogEx::OnFinalRelease();
}

void CMyInputDialog1::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMyInputDialog1, CDialogEx)
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(CMyInputDialog1, CDialogEx)
END_DISPATCH_MAP()

// 注意: 我们添加了对 IID_IMyInputDialog1 的支持来支持类型安全绑定
//  以支持来自 VBA 的类型安全绑定。  此 IID 必须同附加到 .IDL 文件中的
//  调度接口的 GUID 匹配。

// {9a5504a1-843d-44a3-b4b0-d0f10de1b394}
static const IID IID_IMyInputDialog1 =
{0x9a5504a1,0x843d,0x44a3,{0xb4,0xb0,0xd0,0xf1,0x0d,0xe1,0xb3,0x94}};

BEGIN_INTERFACE_MAP(CMyInputDialog1, CDialogEx)
	INTERFACE_PART(CMyInputDialog1, IID_IMyInputDialog1, Dispatch)
END_INTERFACE_MAP()


// CMyInputDialog1 消息处理程序
