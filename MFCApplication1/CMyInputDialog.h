#pragma once
#include "afxdialogex.h"
#include "pch.h"

// CMyInputDialog1 对话框

class CMyInputDialog1 : public CDialogEx
{
	DECLARE_DYNAMIC(CMyInputDialog1)

public:
	CMyInputDialog1(CWnd* pParent = nullptr);   // 标准构造函数
	virtual ~CMyInputDialog1();

	virtual void OnFinalRelease();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MY_INPUT_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

	DECLARE_MESSAGE_MAP()
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()
};
