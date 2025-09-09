
// IP_SCANDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "IP_SCAN.h"
#include "IP_SCANDlg.h"
#include "afxdialogex.h"
#include <thread>
#include <mutex>
#include <WS2tcpip.h>
#include<iphlpapi.h>
#include<vector>
#include <icmpapi.h>
#include <future>
#include "CApplication.h"
#include "CFont0.h"
#include "CRange.h"
#include "CWorkbook.h"
#include "CWorkbooks.h"
#include "CWorksheet.h"
#include "CWorksheets.h"
#pragma comment(lib,"ws2_32.lib")
#pragma comment(lib,"iphlpapi.lib")
#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框
CIPSCANDlg* p_this;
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


// CIPSCANDlg 对话框



CIPSCANDlg::CIPSCANDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_IP_SCAN_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CIPSCANDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST1, m_list);
	DDX_Control(pDX, IDC_IPADDRESS1, m_ip);
	DDX_Control(pDX, IDC_BUTTON2, m_Export);
	DDX_Control(pDX, IDC_BUTTON1, m_Scan);
}

BEGIN_MESSAGE_MAP(CIPSCANDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON1, &CIPSCANDlg::OnBnClickedButton1)
	ON_BN_CLICKED(IDC_BUTTON2, &CIPSCANDlg::OnBnClickedButton2)
END_MESSAGE_MAP()


// CIPSCANDlg 消息处理程序

BOOL CIPSCANDlg::OnInitDialog()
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
	DWORD dwStyle = m_list.GetExtendedStyle();
	dwStyle |= LVS_EX_FULLROWSELECT;//选中某行使整行高亮（只适用与report风格的listctrl）
	dwStyle |= LVS_EX_GRIDLINES;//网格线（只适用与report风格的listctrl）
	dwStyle |= LVS_NOSCROLL;
	m_list.SetExtendedStyle(dwStyle); //设置扩展风格
	m_list.InsertColumn(0, _T("IP"), LVCFMT_CENTER, 100);
	m_list.InsertColumn(1, _T("Host"), LVCFMT_LEFT, 120);
	m_list.InsertColumn(2, _T("MAC"), LVCFMT_LEFT, 120);
	m_list.InsertColumn(3, _T("Ping"), LVCFMT_CENTER, 50);
	//m_list.GetHeaderCtrl()->EnableWindow(false);
	//::SetWindowLong(m_list.GetSafeHwnd(), GWL_EXSTYLE, WS_HSCROLL);
	//m_list.InsertItem(0, _T("192.168.22.92"));
	//m_list.SetItemText(0, 2, _T("error"));
	m_ip.SetAddress(192, 168, 22, 2);
	m_Export.EnableWindow(false);
	p_this = this;
	//m_list.InsertItem(1, _T("192.168.22.92"));
	//m_list.InsertItem(2, _T("456"));

	// TODO: 在此添加额外的初始化代码

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CIPSCANDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

void CIPSCANDlg::OnPaint()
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
HCURSOR CIPSCANDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}



BYTE addr1 = 0, addr2 = 0, addr3 = 0, addr4 = 0;
std::vector<std::string> v_IP;
std::vector< std::future<void> > v_thread;
char szIP[18] = { 0 };
int diff_val = 255 - addr4;

void Create_Thread();
int Get_Host_ByAddr(std::string& szIp, std::string& retHost);
int ICMP_Ping(std::string& szIp, std::string& RetResult);
void CIPSCANDlg::OnBnClickedButton1()
{
	m_list.DeleteAllItems();

	m_Export.EnableWindow(false);
	
	m_ip.GetAddress(addr1, addr2, addr3, addr4);
	v_IP.clear();
	for (int i = addr4; i < 255; i++)
	{
		sprintf_s(szIP, 18, "%d.%d.%d.%d", int(addr1), int(addr2), int(addr3), i);
		v_IP.push_back(szIP);

	}
	auto x=std::thread(Create_Thread);
	x.detach();
	m_Scan.EnableWindow(false);
}
int ICMP_Ping(std::string& szIp, std::string& RetResult)
{
	HANDLE iHwnd = IcmpCreateFile();
	char SendData[32] = { "1234567890" };
	DWORD dwRet = NULL;
	DWORD ReplySize = sizeof(ICMP_ECHO_REPLY) + sizeof(SendData);
	BYTE ReplyBuffer1[120] = { 0 };
	//std::vector<BYTE> ReplyBuffer1 = { 0 };
	//ReplyBuffer1.resize(ReplySize * 2);
	IPAddr u_Addr = NULL;
	inet_pton(AF_INET, szIp.c_str(), &u_Addr); //将char*类型的ip转成10进制,将10进制ip转成二进制ip,因为小端序,所以从右边数,8bit为一个小节,总共4节
	if ((dwRet = IcmpSendEcho(iHwnd, u_Addr, SendData, sizeof(SendData), NULL, ReplyBuffer1, ReplySize * 2, 1000)) != 0)
	{
		ICMP_ECHO_REPLY*  p_Icmp_Echo = (ICMP_ECHO_REPLY*)(ReplyBuffer1);
		char _TimeOut[15] = { 0 };
		::_itoa_s((int)p_Icmp_Echo->RoundTripTime, _TimeOut,10, 10);
		strcat_s(_TimeOut, "ms");
		RetResult = _TimeOut;
		IcmpCloseHandle(iHwnd);
		return 1;
	}
	IcmpCloseHandle(iHwnd);
	return 0;
}
int Get_Host_ByAddr(std::string& szIp, std::string& retHost)
{
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	if (iResult!=0)
	{
		return 0;
	}
	IPAddr Desaddr = NULL;
	inet_pton(AF_INET, szIp.c_str(), &Desaddr);
	struct sockaddr_in addr_dst = {0};
	addr_dst.sin_family = AF_INET;
	addr_dst.sin_addr.S_un.S_addr= Desaddr;
	char hostname[128] = { 0 };
	auto ret=::getnameinfo((sockaddr*)&addr_dst, sizeof(addr_dst), hostname, sizeof(hostname),NULL, NULL, 0);
	if (ret!=0 || strcmp(hostname,szIp.c_str())==0)
	{
		retHost = "error";
		WSACleanup();
		return 0;
	}
	retHost = hostname;
	WSACleanup();
	return 1;
}
int Send_Arp(std::string& szIp,std::string& retMac)
{

#pragma warning(suppress : 4996) //屏蔽inet_addr不安全的提示
	IPAddr Desaddr = NULL;
	inet_pton(AF_INET, szIp.c_str(), &Desaddr);
	//IPAddr destip = inet_addr(desIp);
	PVOID *pMac = nullptr;
	ULONG MacAddr[2] = { 0 };    // Mac地址长度6字节
	ULONG uMacSize = 6;
	char* Arp_Mac = nullptr;
	int rret = 0;
	// 通过ARP报文响应获取MAC地址
	DWORD dwRet = SendARP(Desaddr, 0, &MacAddr, &uMacSize);
	if (dwRet == NO_ERROR)
	{
		BYTE* bPhyAddr = (BYTE*)MacAddr;
		if (uMacSize)
		{
			
			char s_mac[18] = { 0 };
			sprintf_s(s_mac, (size_t)18, "%02X-%02X-%02X-%02X-%02X-%02X",
				(int)bPhyAddr[0],
				(int)bPhyAddr[1],
				(int)bPhyAddr[2],
				(int)bPhyAddr[3],
				(int)bPhyAddr[4],
				(int)bPhyAddr[5]);
			retMac = s_mac;
			
		}

	}
	else
	{
		return 0;

	}

	return 1;
}
void ThreadFunc(int num)
{
	std::string RetPing;
	if (ICMP_Ping(v_IP[num], RetPing))
	{
		p_this->m_list.SetItemText(num, 3, _T(RetPing.c_str()));
	}
	else
	{
		p_this->m_list.SetItemText(num, 3, _T("fail"));
	}

	std::string retHost;
	if (Get_Host_ByAddr(v_IP[num], retHost))
	{
		p_this->m_list.SetItemText(num, 1, _T(retHost.c_str()));
	}
	else
	{
		p_this->m_list.SetItemText(num, 1, _T("fail"));
	}
	std::string retMac;
	if (Send_Arp(v_IP[num], retMac))
	{
		p_this->m_list.SetItemText(num, 2, _T(retMac.c_str()));
	}
	else
	{
		p_this->m_list.SetItemText(num, 2, _T("fail"));
	}
	return;

	
}

void Create_Thread()
{
	for (int i = 0; i < (int)v_IP.size(); i++)
	{
		p_this->m_list.InsertItem(i, _T(v_IP[i].c_str()));
		
		/*auto x = std::thread(ThreadFunc, i);
		x.detach();*/
		
		v_thread.push_back(std::async(std::launch::async, ThreadFunc, i));
	}
	std::for_each(v_thread.begin(), v_thread.end(), [](std::future<void>& f) {
		f.wait();  // 等待当前线程的完成
	});
	OutputDebugStringA("线程执行完毕\r\n");
	p_this->m_Scan.EnableWindow(true);
	p_this->m_Export.EnableWindow(true);
}
//using namespace libxl;

void CIPSCANDlg::OnBnClickedButton2()
{
	CApplication App;//创建应用实例
	CWorkbooks Books;//工作簿，多个Excel文件
	CWorkbook Book;//单个工作簿
	CWorksheets sheets;//多个sheets页面
	CWorksheet sheet;//单个sheet页面
	CRange range;//操作单元格
	CRange iCell;
	LPDISPATCH lpDisp;
	COleVariant vResult;  //COleVariant类是对VARIANT结构的封装
	COleVariant covOptional((long)DISP_E_PARAMNOTFOUND, VT_ERROR);

	if (!App.CreateDispatch(_T("Excel.Application"), NULL))
	{
		AfxMessageBox(_T("无法启动Excel服务器!"));
		return;
	}
	Books = App.get_Workbooks();
	Book = Books.Add(covOptional);
	sheets = Book.get_Worksheets();             //得到books
	sheet = sheets.get_Item(COleVariant((short)1));
	//得到全部Cells
	range.AttachDispatch(sheet.get_Cells());
	CString sText[] = { _T("IP_Addr"), _T("HostsName"), _T("MAC_Addr"),_T("Ping") };
	for (int setnum = 0; setnum < m_list.GetItemCount() + 1; setnum++)   //GetItemCount()列表的里面的条目数量, 横着的  行
	{
		for (int num = 0; num < 4; num++)
		{
			if (!setnum)
			{
				range.put_Item(_variant_t((long)(setnum + 1)), variant_t((long)(num + 1)),
					_variant_t(sText[num]));
			}
			else
			{
				range.put_Item(_variant_t((long)(setnum + 1)), _variant_t((long)(num + 1)),
					_variant_t(m_list.GetItemText(setnum - 1, num)));//GetItemText()获取第setnum-1行，num列的文本
			}
		}
	}
	//保存
	Book.SaveCopyAs(COleVariant("C:\\IP_SCAN.xls"));  //SaveCopyAs在strFile路径下保存为指定格式.xlsx的文件
	Book.put_Saved(true);   //将Workbook的保存状态设置为已保存，即不让系统提示是否人工保存
	App.put_Visible(true);        //设置表可见性

	Books.Close();
	App.Quit();
	//释放对象      
	range.ReleaseDispatch();
	sheet.ReleaseDispatch();
	sheets.ReleaseDispatch();
	Book.ReleaseDispatch();
	Books.ReleaseDispatch();
	App.ReleaseDispatch();
	//Book* book = xlCreateBook();
	//if (book)
	//{
	//	book->setKey("GCCG", "windows-282123090cc0e6036db16b60a1o3p0h9");
	//	Sheet* sheet = book->addSheet("Sheet1");
	//	if (sheet)
	//	{
	//		sheet->writeStr(2, 1, "Hello, World !");
	//		sheet->writeNum(4, 1, 1000);
	//		sheet->writeNum(5, 1, 2000);
	//	}
	//	book->save("example.xls");
	//	book->release();
	//}
	// TODO: 在此添加控件通知处理程序代码
}
