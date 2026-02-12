
// MFCApplication1Dlg.h: 头文件
//

#pragma once
#include "pch.h"
#include "afxwin.h"
#include "MySQLDatabase.h"

// CMFCApplication1Dlg 对话框
class CMFCApplication1Dlg : public CDialogEx
{
// 构造
public:
	CMFCApplication1Dlg(CWnd* pParent = nullptr);	// 标准构造函数
	CString m_strHost;
	CString m_strUser;
	CString m_strPassword;
	CString m_strDatabase;
	unsigned int m_nPort;
	CMySQLDatabase m_db;
	CListBox m_listSqlInformation;
	void ShowResultsInListBox(const std::vector<std::vector<std::string>>& results,
		const std::vector<std::string>& columns);
// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MFCAPPLICATION1_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持


// 实现
protected:
	HICON m_hIcon;

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedConnectSql();
	afx_msg void OnBnClickedCloseSql();
	afx_msg void OnBnClickedInsertData();
	afx_msg void OnBnClickedDeleteData();
	afx_msg void OnBnClickedUpdateData();
	afx_msg void OnBnClickedSelectData();
	afx_msg void OnLbnSelchangeSqlInformation();
};
