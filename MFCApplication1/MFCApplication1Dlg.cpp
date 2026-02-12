
// MFCApplication1Dlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "MFCApplication1.h"
#include "MFCApplication1Dlg.h"
#include "afxdialogex.h"
// 自定义输入对话框类，确保兼容性
class CMyInputDialog : public CDialogEx
{
public:
	CString m_strPrompt;
	CString m_strTitle;
	CString m_strValue;
	BOOL m_bPassword;

	CMyInputDialog(LPCTSTR lpszPrompt, LPCTSTR lpszTitle, LPCTSTR lpszDefault = _T(""), BOOL bPassword = FALSE)
		: CDialogEx(IDD_MY_INPUT_DIALOG, nullptr)
	{
		m_strPrompt = lpszPrompt;
		m_strTitle = lpszTitle;
		m_strValue = lpszDefault;
		m_bPassword = bPassword;
	}

	virtual BOOL OnInitDialog()
	{
		CDialogEx::OnInitDialog();
		SetWindowText(m_strTitle);
		GetDlgItem(IDC_PROMPT)->SetWindowText(m_strPrompt);
		GetDlgItem(IDC_INPUT)->SetWindowText(m_strValue);

		// 如果是密码框，设置密码风格
		if (m_bPassword)
		{
			CEdit* pEdit = (CEdit*)GetDlgItem(IDC_INPUT);
			if (pEdit)
				pEdit->SetPasswordChar('*');
		}

		return TRUE;
	}

	virtual void DoDataExchange(CDataExchange* pDX)
	{
		CDialogEx::DoDataExchange(pDX);
		DDX_Text(pDX, IDC_INPUT, m_strValue);
        
	}

	enum { IDD = IDD_MY_INPUT_DIALOG };

protected:
	DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CMyInputDialog, CDialogEx)
END_MESSAGE_MAP()

// 辅助函数：显示输入对话框
BOOL ShowInputDialog(LPCTSTR lpszPrompt, LPCTSTR lpszTitle, CString& strResult, BOOL bPassword = FALSE)
{
	CMyInputDialog dlg(lpszPrompt, lpszTitle, strResult, bPassword);
	if (dlg.DoModal() == IDOK)
	{
		strResult = dlg.m_strValue;
		return TRUE;
	}
	return FALSE;
}

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CMFCApplication1Dlg 对话框



CMFCApplication1Dlg::CMFCApplication1Dlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_MFCAPPLICATION1_DIALOG, pParent),
	m_strHost(_T("localhost")),
	m_strUser(_T("root")),
	m_strPassword(_T("")),
	m_strDatabase(_T("")),
	m_nPort(3306)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMFCApplication1Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_SQL_INFORMATION, m_listSqlInformation);
}

BEGIN_MESSAGE_MAP(CMFCApplication1Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_CONNECT_SQL, &CMFCApplication1Dlg::OnBnClickedConnectSql)
	ON_BN_CLICKED(IDC_CLOSE_SQL, &CMFCApplication1Dlg::OnBnClickedCloseSql)
	ON_BN_CLICKED(IDC_INSERT_DATA, &CMFCApplication1Dlg::OnBnClickedInsertData)
	ON_BN_CLICKED(IDC_DELETE_DATA, &CMFCApplication1Dlg::OnBnClickedDeleteData)
	ON_BN_CLICKED(IDC_UPDATE_DATA, &CMFCApplication1Dlg::OnBnClickedUpdateData)
	ON_BN_CLICKED(IDC_SELECT_DATA, &CMFCApplication1Dlg::OnBnClickedSelectData)
	ON_LBN_SELCHANGE(IDC_SQL_INFORMATION, &CMFCApplication1Dlg::OnLbnSelchangeSqlInformation)
END_MESSAGE_MAP()


// CMFCApplication1Dlg 消息处理程序

BOOL CMFCApplication1Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// TODO: 在此添加额外的初始化代码

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CMFCApplication1Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CMFCApplication1Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CMFCApplication1Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


// 连接数据库
void CMFCApplication1Dlg::OnBnClickedConnectSql()
{
    CString strHost, strUser, strPassword, strDatabase, strPort;

    // 使用自定义输入对话框
    if (!ShowInputDialog(_T("请输入主机名:"), _T("数据库连接"), strHost))
        return;

    if (!ShowInputDialog(_T("请输入用户名:"), _T("数据库连接"), strUser))
        return;

    if (!ShowInputDialog(_T("请输入密码:"), _T("数据库连接"), strPassword, TRUE))
        return;

    if (!ShowInputDialog(_T("请输入数据库名:"), _T("数据库连接"), strDatabase))
        return;

    if (!ShowInputDialog(_T("请输入端口号:"), _T("数据库连接"), strPort))
        return;

    m_strHost = strHost;
    m_strUser = strUser;
    m_strPassword = strPassword;
    m_strDatabase = strDatabase;
    m_nPort = _ttoi(strPort);

    // 字符串转换
    USES_CONVERSION;
    const char* pHost = T2A(m_strHost);
    const char* pUser = T2A(m_strUser);
    const char* pPassword = T2A(m_strPassword);
    const char* pDatabase = T2A(m_strDatabase);

    if (m_db.Open(pHost, pUser, pPassword, pDatabase, m_nPort))
    {
        AfxMessageBox(_T("数据库连接成功！"));
    }
    else
    {
        AfxMessageBox(_T("数据库连接失败！"));
    }
}

// 关闭数据库连接
void CMFCApplication1Dlg::OnBnClickedCloseSql()
{
    if (m_db.IsConnected())
    {
        m_db.Close();
        AfxMessageBox(_T("数据库连接已关闭！"));
    }
    else
    {
        AfxMessageBox(_T("没有活跃的数据库连接！"));
    }
}

// 插入数据
void CMFCApplication1Dlg::OnBnClickedInsertData()
{
    if (!m_db.IsConnected())
    {
        AfxMessageBox(_T("请先连接数据库！"));
        return;
    }

    CString strTable, strFields, strValues;

    if (!ShowInputDialog(_T("请输入表名:"), _T("插入数据"), strTable))
        return;

    if (!ShowInputDialog(_T("请输入字段名(用逗号分隔):"), _T("插入数据"), strFields))
        return;

    if (!ShowInputDialog(_T("请输入值(用逗号分隔，字符串需加单引号):"), _T("插入数据"), strValues))
        return;

    CString strSQL;
    strSQL.Format(_T("INSERT INTO %s (%s) VALUES (%s)"),
        strTable, strFields, strValues);

    USES_CONVERSION;
    std::string errorMsg;
    if (m_db.ExecuteSQL(T2A(strSQL), errorMsg))
    {
        CString msg;
        msg.Format(_T("数据插入成功！最后插入的ID: %llu"), m_db.GetLastInsertID());
        AfxMessageBox(msg);
    }
    else
    {
        CString msg;
        msg.Format(_T("数据插入失败: %s"), A2T(errorMsg.c_str()));
        AfxMessageBox(msg);
    }
}

// 删除数据
void CMFCApplication1Dlg::OnBnClickedDeleteData()
{
    if (!m_db.IsConnected())
    {
        AfxMessageBox(_T("请先连接数据库！"));
        return;
    }

    CString strTable, strCondition;

    if (!ShowInputDialog(_T("请输入表名:"), _T("删除数据"), strTable))
        return;

    if (!ShowInputDialog(_T("请输入删除条件(如id=1):"), _T("删除数据"), strCondition))
        return;

    CString strSQL;
    strSQL.Format(_T("DELETE FROM %s WHERE %s"), strTable, strCondition);

    USES_CONVERSION;
    std::string errorMsg;
    if (m_db.ExecuteSQL(T2A(strSQL), errorMsg))
    {
        AfxMessageBox(_T("数据删除成功！"));
    }
    else
    {
        CString msg;
        msg.Format(_T("数据删除失败: %s"), A2T(errorMsg.c_str()));
        AfxMessageBox(msg);
    }
}

// 修改数据
void CMFCApplication1Dlg::OnBnClickedUpdateData()
{
    if (!m_db.IsConnected())
    {
        AfxMessageBox(_T("请先连接数据库！"));
        return;
    }

    CString strTable, strSet, strCondition;

    if (!ShowInputDialog(_T("请输入表名:"), _T("更新数据"), strTable))
        return;

    if (!ShowInputDialog(_T("请输入更新内容(如name='new'):"), _T("更新数据"), strSet))
        return;

    if (!ShowInputDialog(_T("请输入更新条件(如id=1):"), _T("更新数据"), strCondition))
        return;

    CString strSQL;
    strSQL.Format(_T("UPDATE %s SET %s WHERE %s"), strTable, strSet, strCondition);

    USES_CONVERSION;
    std::string errorMsg;
    if (m_db.ExecuteSQL(T2A(strSQL), errorMsg))
    {
        AfxMessageBox(_T("数据更新成功！"));
    }
    else
    {
        CString msg;
        msg.Format(_T("数据更新失败: %s"), A2T(errorMsg.c_str()));
        AfxMessageBox(msg);
    }
}

// 查询数据
void CMFCApplication1Dlg::OnBnClickedSelectData()
{
    if (!m_db.IsConnected())
    {
        AfxMessageBox(_T("请先连接数据库！"));
        return;
    }

    CString strSQL;

    if (!ShowInputDialog(_T("请输入查询SQL语句:"), _T("查询数据"), strSQL))
        return;

    USES_CONVERSION;
    std::vector<std::vector<std::string>> results;
    std::vector<std::string> columns;
    std::string errorMsg;

    if (m_db.Query(T2A(strSQL), results, columns, errorMsg))
    {
        if (results.empty())
        {
            AfxMessageBox(_T("查询成功，但未找到匹配的数据！"));
        }
        else
        {
            CString msg;
            msg.Format(_T("查询成功，共找到 %d 条记录！"), results.size());
            AfxMessageBox(msg);
            ShowResultsInListBox(results, columns);
        }
    }
    else
    {
        CString msg;
        msg.Format(_T("查询失败: %s"), A2T(errorMsg.c_str()));
        AfxMessageBox(msg);
    }
}

//// 显示结果到ListBox
//void CMFCApplication1Dlg::ShowResultsInListBox(const std::vector<std::vector<std::string>>& results,
//    const std::vector<std::string>& columns)
//{
//    USES_CONVERSION;
//    m_listSqlInformation.ResetContent();
//
//    if (!columns.empty())
//    {
//        CString strLine;
//        for (size_t i = 0; i < columns.size(); i++)
//        {
//            if (i > 0) strLine += _T(" | ");
//            strLine += A2T(columns[i].c_str());
//        }
//        m_listSqlInformation.AddString(strLine);
//        m_listSqlInformation.AddString(_T("---------------------------------------------------"));
//    }
//
//    for (const auto& row : results)
//    {
//        CString strLine;
//        for (size_t i = 0; i < row.size(); i++)
//        {
//            if (i > 0) strLine += _T(" | ");
//            strLine += A2T(row[i].c_str());
//        }
//        m_listSqlInformation.AddString(strLine);
//    }
//}

void CMFCApplication1Dlg::ShowResultsInListBox(const std::vector<std::vector<std::string>>& results,
    const std::vector<std::string>& columns)
{
    // 1. 先检查ListBox控件是否有效（句柄是否存在）
    if (m_listSqlInformation.GetSafeHwnd() == NULL)
    {
        AfxMessageBox(_T("ListBox控件未初始化！"));
        return;
    }

    // 2. 清空列表（先确认控件有效再操作）
    m_listSqlInformation.ResetContent();

    // 3. 安全的字符串转换（替代A2T宏，避免潜在问题）
    auto AnsiToCString = [](const char* ansiStr) -> CString
        {
            if (!ansiStr) return _T("");
            // 计算转换所需的缓冲区大小
            int len = MultiByteToWideChar(CP_ACP, 0, ansiStr, -1, NULL, 0);
            if (len <= 0) return _T("");
            // 分配缓冲区并转换
            CString wstr;
            WCHAR* buffer = wstr.GetBuffer(len);
            MultiByteToWideChar(CP_ACP, 0, ansiStr, -1, buffer, len);
            wstr.ReleaseBuffer();
            return wstr;
        };

    // 4. 添加列名
    if (!columns.empty())
    {
        CString strLine;
        for (size_t i = 0; i < columns.size(); i++)
        {
            if (i > 0) strLine += _T(" | ");
            // 使用安全转换函数
            strLine += AnsiToCString(columns[i].c_str());
        }
        // 再次检查控件有效性后添加
        if (m_listSqlInformation.GetSafeHwnd() != NULL)
        {
            m_listSqlInformation.AddString(strLine);
            m_listSqlInformation.AddString(_T("---------------------------------------------------"));
        }
    }

    // 5. 添加数据行
    for (const auto& row : results)
    {
        CString strLine;
        for (size_t i = 0; i < row.size(); i++)
        {
            if (i > 0) strLine += _T(" | ");
            // 使用安全转换函数
            strLine += AnsiToCString(row[i].c_str());
        }
        // 再次检查控件有效性后添加
        if (m_listSqlInformation.GetSafeHwnd() != NULL)
        {
            m_listSqlInformation.AddString(strLine);
        }
    }
}

// ListBox选择变化事件
void CMFCApplication1Dlg::OnLbnSelchangeSqlInformation()
{
    int nIndex = m_listSqlInformation.GetCurSel();
    if (nIndex >= 0)
    {
        CString strText;
        m_listSqlInformation.GetText(nIndex, strText);
        // 可选：显示选中项信息
        // CString msg;
        // msg.Format(_T("选中内容: %s"), strText);
        // AfxMessageBox(msg);
    }
}
