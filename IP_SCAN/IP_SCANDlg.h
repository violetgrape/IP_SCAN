
// IP_SCANDlg.h: 头文件
//

#pragma once


// CIPSCANDlg 对话框
class CIPSCANDlg : public CDialogEx
{
// 构造
public:
	CIPSCANDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IP_SCAN_DIALOG };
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
	friend void ThreadFunc(int num);
	CListCtrl m_list;
	void OnBnClickedButton1();
	CIPAddressCtrl m_ip;

	afx_msg void OnBnClickedButton2();
	CButton m_Export;
	CButton m_Scan;
};
