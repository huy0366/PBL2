#pragma once
#include <iostream>
#include "DataBase.h"
#include <ctime>
using namespace std;

enum class TieuChiSapXep
{
    MNV_TANG,
    MNV_GIAM,
    TEN_TANG,
    TEN_GIAM,
    NGAYSINH_TANG,
    NGAYSINH_GIAM,
    THAM_NIEN_GIAM,
    THAM_NIEN_TANG,
    LUONGFT_GIAM,
    LUONGFT_TANG,
    LUONGPT_GIAM,
    LUONGPT_TANG
};

class QLNV
{
private:
    DataBase *DB;

    int tuoiToiThieu;
    int tuoiToiDa;
    int bacToiDa;
    int soNgayCongChuan;
    int soGioToiDaPartTime;

    string tienToMa;
    int maTiepTheo;

    Date ngayHienTai;

    // string fileLog; // "data/log.txt"
    // string nguoiDangNhap;
    // int quyenHan; // vd 0: xem, 1: sửa, 2: admin

    double lcb(Employee *) const;
    static bool MNVIncrease(Employee *x, Employee *y) { return x->get_mnv() < y->get_mnv(); }
    static bool MNVDecrease(Employee *x, Employee *y) { return x->get_mnv() > y->get_mnv(); }

    static bool NameIncrease(Employee *x, Employee *y) { return x->get_name() < y->get_name(); }
    static bool NameDecrease(Employee *x, Employee *y) { return x->get_name() > y->get_name(); }

    static bool DateIncrease(Employee *x, Employee *y) { return x->get_NgaySinh() < y->get_NgaySinh(); }
    static bool DateDecrease(Employee *x, Employee *y) { return x->get_NgaySinh() > y->get_NgaySinh(); }

    static bool NgayLamIncrease(Employee *x, Employee *y) { return x->get_NgayLamViec() < y->get_NgayLamViec(); }
    static bool NgayLamDecrease(Employee *x, Employee *y) { return x->get_NgayLamViec() > y->get_NgayLamViec(); }
    static QLNV *current;
    static string loaiLoc; // "FullTime" hoặc "PartTime"

    static bool LuongIncrease(Employee *x, Employee *y)
    {
        bool xOK = x->get_LoaiNV() == loaiLoc;
        bool yOK = y->get_LoaiNV() == loaiLoc;
        if (xOK != yOK)
            return xOK;
        if (!xOK)
            return false;
        return current->TinhLuong(x) < current->TinhLuong(y);
    }
    static bool LuongDecrease(Employee *x, Employee *y)
    {
        bool xOK = x->get_LoaiNV() == loaiLoc;
        bool yOK = y->get_LoaiNV() == loaiLoc;
        if (xOK != yOK)
            return xOK;
        if (!xOK)
            return false;
        return current->TinhLuong(x) > current->TinhLuong(y);
    }

    bool CheckEmployee(Employee *); // có hợp lệ không, không thì throw (LƯU Ý: chưa check trùng)
    bool CheckPhongBan(PhongBan *);
    bool CheckChucVu(ChucVu *);
    bool CheckVTVL(ViTriViecLam *);
    bool CheckMucLuong(MucLuong *);

public:
    QLNV(/* args */);

    static bool LaChucVuMacDinh(const string &);
    // đếm nv
    int DemNVThamChieuPB(PhongBan *);
    int DemNVThamChieuCV(ChucVu *);
    int DemNVThamChieuVT(ViTriViecLam *);
    int DemNVThamChieuML(const string &, int, const string &);
    // thêm
    bool ThemEmployee(Employee *, Node<Employee> * = nullptr);
    bool ThemPhongBan(PhongBan *);
    bool ThemChucVu(ChucVu *);
    bool ThemViTri(ViTriViecLam *);
    bool ThemMucLuong(MucLuong *);
    // xóa
    bool XoaEmployee(Employee *);
    bool XoaPhongBan(PhongBan *);
    bool XoaChucVu(ChucVu *);
    bool XoaViTri(ViTriViecLam *);
    bool XoaMucLuong(MucLuong *);
    // sửa
    bool SuaEmployee(Employee *, const int & = 0); // 0 là không chỉ loại nv, 1 là chỉ loại nv part qua full
    bool SuaChucVu(ChucVu *);
    bool SuaPhongBan(PhongBan *);
    bool SuaVTVL(ViTriViecLam *);
    bool SuaMucLuong(MucLuong *);

    // find
    Employee *TimTheoMa(const string &);
    List<Employee> *TimTheoTen(const string &);
    List<Employee> *TimTheoPhongBan(const string &);
    List<Employee> *TimTheoChucVu(const string &);

    int get_age();
    // double TinhLuong(const string &);
    // double TongQuyLuong();
    // double TongQuyLuongPhongBan(const string &);
    // Employee *LuongCaoNhat();
    // Employee *LuongThapNhat();
    // int DemTheoPhongBan(const string &);
    // void ThongKeTheoPhongBan();
    // void DanhSachTheoThamNien();

    MucLuong *get_MucLuong(Employee *e) const;
    long long get_LuongCoBan(Employee *e) const;
    long long TinhLuong(Employee *e) const;

    // ================= CHẤM CÔNG & LƯƠNG THEO THÁNG =================
    double TinhNgayCongThang(Employee *e, int thang, int nam, double &gioOT) const;
    double TinhGioLamThang(Employee *e, int thang, int nam, double &gioOT) const;
    long long TinhLuongThang(Employee *e, int thang, int nam, double &cong_hoac_gio, double &gioOT, long long &tienOT) const;
    long long TinhLuongThang(Employee *e, int thang, int nam) const;
    bool ChamCongNhanVien(Employee *e, const Date &d, int tt, double gio, const string &gc);
    void DongBoChamCong(int thang, int nam);
    bool DaChotLuongThang(int thang, int nam) const;
    bool XuatBangLuongThang(int thang, int nam);
    // ================= Sắp xếp & hiển thị =================
    DataBase *get_DB() const;
    void SapXep(TieuChiSapXep);
    int get_soFT() const;
    int get_soPT() const;
    ~QLNV();
};

QLNV::QLNV(/* args */)
{
    this->DB = new DataBase();
    this->DB->ReadAll();
    tuoiToiThieu = 18;
    tuoiToiDa = 60;
    bacToiDa = 5;
    soNgayCongChuan = 26;
    soGioToiDaPartTime = 80;
    tienToMa = "NV";
    maTiepTheo = 1;
    ngayHienTai = Date::DateHienTai();
    this->DongBoChamCong(ngayHienTai.get_month(), ngayHienTai.get_year());
}

QLNV::~QLNV()
{
    this->DB->SaveAll();
    delete DB;
}

double QLNV::lcb(Employee *e) const
{
    if (!e || !e->get_ViTri()) // thêm check này
        return -1;             // trả về -1 báo hiệu không hợp lệ
    string mvt = e->get_MaViTri();
    int bac = e->get_BacViTri();
    string loainv = e->get_LoaiNV();
    MucLuong *ml = DB->FindML(mvt, bac, loainv);
    if (!ml)
        return -1; // thêm check này
    return ml->get_Luong();
}
inline QLNV *QLNV::current = nullptr;
inline string QLNV::loaiLoc = "";

bool QLNV::LaChucVuMacDinh(const string &maCV)
{
    for (int i = 1; i <= 14; i++)
    {
        string ma = (i < 10) ? ("CV0" + to_string(i)) : ("CV" + to_string(i));
        if (maCV == ma)
            return true;
    }
    return false;
}

bool QLNV::CheckEmployee(Employee *e)
{
    if (e == nullptr)
        throw string("Chưa có thông tin nhân viên!");
    if (e->get_mnv().empty())
        throw string("Chưa nhập mã nhân viên!");
    if (e->get_name().empty())
        throw string("Chưa nhập họ và tên nhân viên!");
    if (e->get_sex().empty())
        throw string("Chưa chọn giới tính!");
    if (e->get_PhongBan() == nullptr)
        throw string("Chưa chọn phòng ban!");
    if (e->get_ChucVu() == nullptr)
        throw string("Chưa chọn chức vụ!");
    if (e->get_ViTri() == nullptr)
        throw string("Chưa chọn vị trí việc làm!");

    string maCV = e->get_ChucVu()->get_MaChucVu();
    if (e->get_PhongBan()->get_TruongPhong() != nullptr && maCV == "CV10")
        if (e->get_PhongBan()->get_TruongPhong()->get_mnv() != e->get_mnv())
            throw string("Phòng ban này đã có trưởng phòng!");

    bool laGiamDoc = (maCV == "CV01") ||
                     (maCV.size() == 4 && maCV.substr(0, 3) == "CV0" && maCV[3] >= '3' && maCV[3] <= '9');

    if (laGiamDoc)
    {
        Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
        while (p != nullptr)
        {
            if (p->Data != nullptr &&
                p->Data->get_ChucVu() == e->get_ChucVu() &&
                p->Data->get_mnv() != e->get_mnv())
            {
                throw string("Chức vụ " + e->get_ChucVu()->get_TenChucVu() +
                             " chỉ được có 1 nhân viên (đã có " + p->Data->get_mnv() + ")!");
            }
            p = p->Next;
        }
    }

    if (e->get_NgaySinh().empty())
        throw string("Ngày sinh không hợp lệ!");
    if (e->get_NgayLamViec().empty())
        throw string("Ngày vào làm không hợp lệ!");
    if (e->get_NgaySinh() > ngayHienTai)
        throw string("Ngày sinh không được lớn hơn ngày hiện tại!");
    if (e->get_NgayLamViec() > ngayHienTai)
        throw string("Ngày vào làm không được lớn hơn ngày hiện tại!");
    if (e->get_NgayLamViec() < e->get_NgaySinh())
        throw string("Ngày vào làm phải sau ngày sinh!");

    int tuoi = (this->ngayHienTai - e->get_NgaySinh()).get_year();
    if (tuoi < this->tuoiToiThieu)
        throw string("Nhân viên chưa đủ 18 tuổi!");
    if (tuoi > this->tuoiToiDa)
        throw string("Nhân viên vượt quá tuổi tối đa (60 tuổi)!");
    if (e->get_BacViTri() < 1)
        throw string("Chưa chọn bậc lương!");
    if (e->get_BacViTri() > bacToiDa)
        throw string("Bậc lương vượt quá bậc tối đa!");
    int tuoiKhiVaoLam = (e->get_NgayLamViec() - e->get_NgaySinh()).get_year();
    if (tuoiKhiVaoLam < this->tuoiToiThieu)
        throw string("Tuổi tính đến ngày vào làm chưa đủ 18 tuổi!");
    return true;
}
bool QLNV::CheckPhongBan(PhongBan *pb)
{
    if (pb == nullptr)
        throw string("Chưa có thông tin phòng ban!");
    if (pb->get_MaPhongBan().empty())
        throw string("Chưa nhập mã phòng ban!");
    if (pb->get_TenPhongBan().empty())
        throw string("Chưa nhập tên phòng ban!");
    if (pb->get_NgayThanhLap().empty())
        throw string("Vui lòng chọn ngày thành lập hợp lệ!");
    if (pb->get_NgayThanhLap() > Date::DateHienTai())
        throw string("Ngày thành lập lớn hơn ngày hiện tại!");
    return true;
}
bool QLNV::CheckChucVu(ChucVu *cv)
{
    if (cv == nullptr)
        throw string("Chưa có thông tin chức vụ!");
    if (cv->get_MaChucVu().empty())
        throw string("Chưa nhập mã chức vụ!");
    if (cv->get_TenChucVu().empty())
        throw string("Chưa nhập tên chức vụ!");
    if (cv->get_PhuCap() < 0)
        throw string("Phụ cấp không thể âm!");
    return true;
}
bool QLNV::CheckVTVL(ViTriViecLam *vt)
{
    if (vt == nullptr)
        throw string("Chưa có thông tin vị trí việc làm!");
    if (vt->get_MaVTVL().empty())
        throw string("Chưa nhập mã vị trí việc làm!");
    if (vt->get_TenVTVL().empty())
        throw string("Chưa nhập tên vị trí việc làm!");
    return true;
}
bool QLNV::CheckMucLuong(MucLuong *ml)
{
    if (ml == nullptr)
        throw string("Chưa có thông tin mức lương!");
    if (ml->get_Bac_VTVL() < 1)
        throw string("Bậc lương không được nhỏ hơn 1!");
    if (ml->get_Luong() < 0)
        throw string("Mức lương không được là số âm!");
    if (ml == nullptr)
        throw string("Không tìm thấy mức lương!");
    if (ml->get_Luong() <= 0)
        throw string("Mức lương phải lớn hơn 0!");
    if (ml->get_Bac_VTVL() > 5 && ml->get_Bac_VTVL() < 1)
        throw string("Lỗi bậc");
    if (ml == nullptr)
        throw string("Chưa có thông tin mức lương!");

    const int BAC_MAX = 5;
    string maVT = ml->get_Ma_VTVL();
    int bac = ml->get_Bac_VTVL();
    string loai = ml->get_Loai_NV();
    long long luong = ml->get_Luong();

    if (bac < 1 || bac > BAC_MAX)
        throw string("Bậc lương phải từ 1 đến " + to_string(BAC_MAX) + "!");
    if (luong <= 0)
        throw string("Mức lương phải lớn hơn 0!");

    // Bậc liền trước (gần nhất đang có). Không có thì coi lương trước = 0
    long long luongTruoc = 0;
    int bacTruoc = 0;
    for (int b = bac - 1; b >= 1; b--)
    {
        MucLuong *p = DB->FindML(maVT, b, loai);
        if (p != nullptr)
        {
            luongTruoc = p->get_Luong();
            bacTruoc = b;
            break;
        }
    }

    // Bậc liền sau (gần nhất đang có). Không có thì coi lương sau = vô cùng
    long long luongSau = 1e18;
    int bacSau = 0;
    for (int b = bac + 1; b <= BAC_MAX; b++)
    {
        MucLuong *p = DB->FindML(maVT, b, loai);
        if (p != nullptr)
        {
            luongSau = p->get_Luong();
            bacSau = b;
            break;
        }
    }

    if (bacTruoc > 0 && luong <= luongTruoc)
        throw string("Lương bậc " + to_string(bac) + " phải lớn hơn lương bậc " + to_string(bacTruoc) +
                     " (" + to_string(luongTruoc) + ")!");
    if (bacSau > 0 && luong >= luongSau)
        throw string("Lương bậc " + to_string(bac) + " phải nhỏ hơn lương bậc " + to_string(bacSau) +
                     " (" + to_string(luongSau) + ")!");
    return true;
    return true;
}

int QLNV::DemNVThamChieuPB(PhongBan *pb)
{
    if (pb == nullptr)
        return 0;
    return pb->get_ListNV()->get_size();
}
int QLNV::DemNVThamChieuCV(ChucVu *cv)
{
    if (cv == nullptr)
        return 0;
    int c = 0;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data->get_ChucVu() == cv)
            ++c;
        p = p->Next;
    }
    return c;
}
int QLNV::DemNVThamChieuVT(ViTriViecLam *vt)
{
    if (vt == nullptr)
        return 0;
    int c = 0;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data->get_ViTri() == vt)
            ++c;
        p = p->Next;
    }
    return c;
}
int QLNV::DemNVThamChieuML(const string &ma, int bac, const string &loai)
{
    int c = 0;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data->get_ViTri() && p->Data->get_MaViTri() == ma && p->Data->get_BacViTri() == bac && p->Data->get_LoaiNV() == loai)
            ++c;
        p = p->Next;
    }
    return c;
}

bool QLNV::ThemEmployee(Employee *e, Node<Employee> *p)
{

    CheckEmployee(e);
    if (DB->FindEmployee(e->get_mnv()) != nullptr)
        throw string("Trùng mã nhân viên đã tồn tại");
    this->DB->Insert(e, p);
    return 1;
}
bool QLNV::ThemPhongBan(PhongBan *pb)
{
    CheckPhongBan(pb);
    if (DB->FindPB(pb->get_MaPhongBan()) != nullptr)
        throw string("trùng mã phòng ban");
    this->DB->Insert(pb);
    return 1;
}
bool QLNV::ThemChucVu(ChucVu *cv)
{

    CheckChucVu(cv);
    if (DB->FindCV(cv->get_MaChucVu()) != nullptr)
        throw string("trùng mã Chức Vụ");
    this->DB->Insert(cv);
    return 1;
}
bool QLNV::ThemViTri(ViTriViecLam *vt)
{

    CheckVTVL(vt);
    if (DB->FindVTVL(vt->get_MaVTVL()) != nullptr)
        throw string("trùng mã Vị Trí Việc Làm");
    this->DB->Insert(vt);
    return 1;
}
bool QLNV::ThemMucLuong(MucLuong *ml)
{

    CheckMucLuong(ml);
    if (DB->FindML(ml->get_Ma_VTVL(), ml->get_Bac_VTVL(), ml->get_Loai_NV()) != nullptr)
        throw string("Trùng mức lương (vị trí/bậc/loại)");
    DB->Insert(ml);
    return 1;
}

bool QLNV::XoaEmployee(Employee *e)
{

    if (e == nullptr)
        throw string("NULL"); //????
    this->DB->Remove(e);      // gỡ khỏi Hash + List
    delete e;                 // QuanLyNhanVien/DataBase là chủ sở hữu
    return true;
}
bool QLNV::XoaPhongBan(PhongBan *pb)
{

    if (pb == nullptr)
        throw string("Không tìm thấy phòng ban mã ");
    int n = DemNVThamChieuPB(pb);
    if (n > 0)
        throw string("Không thể xóa phòng ban mã " + pb->get_MaPhongBan() + ": còn " + to_string(n) + " nhân viên");
    DB->Remove(pb);
    delete pb;
    return true;
}
bool QLNV::XoaChucVu(ChucVu *cv)
{
    if (LaChucVuMacDinh(cv->get_MaChucVu()))
        throw string("Không thể xóa chức vụ mặc định (" + cv->get_MaChucVu() + ")!");
    if (cv == nullptr)
        throw string("Không tìm thấy chức vụ mã ");
    if (LaChucVuMacDinh(cv->get_MaChucVu()))
        throw string("Không thể xóa chức vụ mặc định (" + cv->get_MaChucVu() + ")!");
    int n = DemNVThamChieuCV(cv);
    if (n > 0)
        throw string("Không thể xóa chức vụ mã " + cv->get_MaChucVu() + ": còn " + to_string(n) + " nhân viên");
    DB->Remove(cv);
    delete cv;
    return true;
}
bool QLNV::XoaViTri(ViTriViecLam *vt)
{

    if (!vt)
        throw string("Không tìm thấy vị trí mã ");
    int n = DemNVThamChieuVT(vt);
    if (n > 0)
        throw string("Không thể xóa vị trí " + vt->get_MaVTVL() + ": còn " + to_string(n) + " nhân viên");

    DB->Remove(vt);
    Node<MucLuong> *p = DB->get_ListML()->get_header()->Next;
    while (p != nullptr)
    {
        Node<MucLuong> *next = p->Next;
        if (p->Data && p->Data->get_Ma_VTVL() == vt->get_MaVTVL())
            DB->Remove(p->Data);
        p = next;
    }
    delete vt;
    return true;
}

bool QLNV::XoaMucLuong(MucLuong *ml)
{
    if (ml == nullptr)
        throw string("Không tìm thấy mức lương!");
    int n = DemNVThamChieuML(ml->get_Ma_VTVL(), ml->get_Bac_VTVL(), ml->get_Loai_NV());
    if (n > 0)
        throw string("Không thể xóa mức lương vị trí " + ml->get_Ma_VTVL() + " bậc " + to_string(ml->get_Bac_VTVL()) + ": còn " + to_string(n) + " nhân viên đang áp dụng!");
    DB->Remove(ml);
    delete ml;
    return true;
}

bool QLNV::SuaEmployee(Employee *e, const int &loai)
{
    CheckEmployee(e);
    if (loai == 0) // không sửa loại nv
    {
        DB->Repair(e);
    }
    else
    {
        Employee *oldEmp = this->TimTheoMa(e->get_mnv());
        Node<ChamCong> *cc = this->get_DB()->get_ListCC()->get_header()->Next;
        while (cc != nullptr)
        {
            if (cc->Data != nullptr && cc->Data->get_NV() == oldEmp)
                cc->Data->set_NV(e);
            cc = cc->Next;
        }
        this->XoaEmployee(oldEmp);
        this->ThemEmployee(e);
    }
    return 1;
}
bool QLNV::SuaChucVu(ChucVu *cv)
{
    CheckChucVu(cv);
    ChucVu *cvOld = DB->FindCV(cv->get_MaChucVu());
    if (cvOld != nullptr && LaChucVuMacDinh(cv->get_MaChucVu()) &&
        cv->get_TenChucVu() != cvOld->get_TenChucVu())
    {
        throw string("Không được phép sửa tên chức vụ mặc định (" + cv->get_MaChucVu() + ")!");
    }
    DB->Repair(cv);
    return 1;
}
bool QLNV::SuaPhongBan(PhongBan *pb)
{
    CheckPhongBan(pb);
    DB->Repair(pb);
    return 1;
}
bool QLNV::SuaVTVL(ViTriViecLam *vt)
{

    CheckVTVL(vt);
    DB->Repair(vt);
    return 1;
}
bool QLNV::SuaMucLuong(MucLuong *ml)
{
    CheckMucLuong(ml);
    DB->Repair(ml);
    return 1;
}

// xem lại
Employee *QLNV::TimTheoMa(const string &ma)
{
    return this->DB->FindEmployee(ma);
}
List<Employee> *QLNV::TimTheoTen(const string &ten)
{
    List<Employee> *res = new List<Employee>();
    if (!DB || !DB->get_ListEmployee())
        return res;

    string keyLower = ten;
    for (char &c : keyLower)
        c = (char)tolower((unsigned char)c);

    Node<Employee> *tail = res->get_header();
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
        {
            string nameLower = p->Data->get_name();
            for (char &c : nameLower)
                c = (char)tolower((unsigned char)c);
            if (nameLower.find(keyLower) != string::npos)
            {
                res->insert(p->Data, tail);
                tail = tail->Next;
            }
        }
        p = p->Next;
    }
    return res;
}
List<Employee> *QLNV::TimTheoPhongBan(const string &maPB)
{
    List<Employee> *res = new List<Employee>();
    if (!DB || !DB->get_ListEmployee())
        return res;

    Node<Employee> *tail = res->get_header();
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_PhongBan() && p->Data->get_MaPhongBan() == maPB)
        {
            res->insert(p->Data, tail);
            tail = tail->Next;
        }
        p = p->Next;
    }
    return res;
}
List<Employee> *QLNV::TimTheoChucVu(const string &maCV)
{
    List<Employee> *res = new List<Employee>();
    if (!DB || !DB->get_ListEmployee())
        return res;

    Node<Employee> *tail = res->get_header();
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_ChucVu() && p->Data->get_MaChucVu() == maCV)
        {
            res->insert(p->Data, tail);
            tail = tail->Next;
        }
        p = p->Next;
    }
    return res;
}
/*
double QLNV::TinhLuong(const string &ma) // mã nhân viên
{
    try
    {
        Employee *e = DB->FindEmployee(ma);
        if (!e)
            throw "Không tìm thấy nhân viên mã " + ma;
        double lcb = this->lcb(e);
        return lcb < 0 ? -1 : e->get_ThucLinh(lcb);
    }
    catch (const char *e)
    {
        throw;
    }
    catch (...)
    {
        throw;
    }
}
double QLNV::TongQuyLuong()
{
    double tong = 0;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        Employee *e = p->Data;
        double lcb1 = lcb(e);
        if (lcb1 >= 0)
            tong += p->Data->get_ThucLinh(lcb1);
        p = p->Next;
    }
    return tong;
}
double QLNV::TongQuyLuongPhongBan(const string &maPB)
{
    double tong = 0;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        Employee *e = p->Data;
        if (e && e->get_PhongBan() && e->get_MaPhongBan() == maPB)
        {
            double lcb1 = lcb(e);
            if (lcb1 >= 0)
                tong += e->get_ThucLinh(lcb1);
        }
        p = p->Next;
    }
    return tong;
}
Employee *QLNV::LuongCaoNhat()
{
    Employee *best = nullptr;
    double max = -1;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        Employee *e = p->Data;
        if (e != nullptr)
        {
            double lcb1 = lcb(e);
            if (lcb1 >= 0)
            {
                double l = e->get_ThucLinh(lcb1);
                if (l > max)
                {
                    max = l;
                    best = e;
                }
            }
        }
        p = p->Next;
    }
    return best;
}
Employee *QLNV::LuongThapNhat()
{
    Employee *lowest = nullptr;
    double min = -1;
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        Employee *e = p->Data;
        if (e != nullptr)
        {
            double lcb1 = lcb(e);
            if (lcb1 >= 0)
            {
                double l = e->get_ThucLinh(lcb1);
                if (lowest == nullptr || l < min)
                {
                    min = l;
                    lowest = e;
                }
            }
        }
        p = p->Next;
    }
    return lowest;
}
void QLNV::ThongKeTheoPhongBan()
{
    cout << left
         << setw(8) << "Ma PB"
         << setw(25) << "Ten Phong Ban"
         << setw(10) << "So NV"
         << setw(20) << "Tong Quy Luong (VND)" << "\n";
    cout << string(63, '-') << "\n";
    Node<PhongBan> *pb = DB->get_ListPB()->get_header()->Next;
    while (pb != nullptr)
    {
        if (pb->Data == nullptr)
        {
            pb = pb->Next;
            continue;
        }
        string ma = pb->Data->get_MaPhongBan();
        int soNV = DemNVThamChieuPB(ma);
        double tong = TongQuyLuongPhongBan(ma);
        cout << left
             << setw(8) << ma
             << setw(25) << pb->Data->get_TenPhongBan()
             << setw(10) << soNV
             << fixed << setprecision(0) << tong << "\n";
        pb = pb->Next;
    }
}
void QLNV::DanhSachTheoThamNien()
{
    SapXep(TieuChiSapXep::THAM_NIEN_GIAM);
    cout << left
         << setw(5) << "STT"
         << setw(10) << "Ma NV"
         << setw(22) << "Ho Ten"
         << setw(14) << "Ngay Vao Lam"
         << "Tham Nien" << "\n";
    cout << string(65, '-') << "\n";
    Node<Employee> *p = DB->get_ListEmployee()->get_header()->Next;
    int stt = 1;
    while (p != nullptr)
    {
        if (p->Data == nullptr)
        {
            p = p->Next;
            continue;
        }
        Date ngayVao = p->Data->get_NgayLamViec();
        Date tn = ngayHienTai - ngayVao;
        cout << left
             << setw(5) << stt++
             << setw(10) << p->Data->get_mnv()
             << setw(22) << p->Data->get_name()
             << setw(14) << ngayVao
             << tn.get_year() << " nam " << tn.get_month() << " thang\n";
        p = p->Next;
    }
}
*/
MucLuong *QLNV::get_MucLuong(Employee *e) const
{
    if (e == nullptr || e->get_ViTri() == nullptr)
        return nullptr;

    return this->DB->FindML(
        e->get_MaViTri(),
        e->get_BacViTri(),
        e->get_LoaiNV());
}
long long QLNV::get_LuongCoBan(Employee *e) const
{
    return this->lcb(e);
}
long long QLNV::TinhLuong(Employee *e) const
{
    if (e == nullptr)
        return -1;
    long long luongCB = this->lcb(e);
    if (luongCB < 0)
        return -1; // Không tìm thấy mức lương hợp lệ

    double cong_hoac_gio = 0.0, gioOT = 0.0;
    long long tienOT = 0;
    long long thucLinh = this->TinhLuongThang(e, ngayHienTai.get_month(), ngayHienTai.get_year(), cong_hoac_gio, gioOT, tienOT);
    if (cong_hoac_gio > 0 || gioOT > 0)
    {
        return thucLinh;
    }
    return e->get_ThucLinh(luongCB);
}

DataBase *QLNV::get_DB() const
{
    return DB;
}

void QLNV::SapXep(TieuChiSapXep t)
{
    List<Employee> *l = DB->get_ListEmployee();
    switch (t)
    {
    case TieuChiSapXep::MNV_TANG:
        l->sort(MNVIncrease);
        break;
    case TieuChiSapXep::MNV_GIAM:
        l->sort(MNVDecrease);
        break;
    case TieuChiSapXep::TEN_TANG:
        l->sort(NameIncrease);
        break;
    case TieuChiSapXep::TEN_GIAM:
        l->sort(NameDecrease);
        break;
    case TieuChiSapXep::NGAYSINH_TANG:
        l->sort(DateIncrease);
        break;
    case TieuChiSapXep::NGAYSINH_GIAM:
        l->sort(DateDecrease);
        break;
    case TieuChiSapXep::THAM_NIEN_GIAM:
        l->sort(NgayLamIncrease);
        break; // ngày vào sớm = thâm niên cao
    case TieuChiSapXep::THAM_NIEN_TANG:
        l->sort(NgayLamDecrease);
        break;
    case TieuChiSapXep::LUONGFT_TANG:
        current = this;
        loaiLoc = "FullTime";
        l->sort(LuongIncrease);
        break;
    case TieuChiSapXep::LUONGFT_GIAM:
        current = this;
        loaiLoc = "FullTime";
        l->sort(LuongDecrease);
        break;
    case TieuChiSapXep::LUONGPT_TANG:
        current = this;
        loaiLoc = "PartTime";
        l->sort(LuongIncrease);
        break;
    case TieuChiSapXep::LUONGPT_GIAM:
        current = this;
        loaiLoc = "PartTime";
        l->sort(LuongDecrease);
        break;
    }
}

int QLNV::get_soFT() const { return DB->get_soFT(); }
int QLNV::get_soPT() const { return DB->get_soPT(); }

inline double QLNV::TinhNgayCongThang(Employee *e, int thang, int nam, double &gioOT) const
{
    gioOT = 0.0;
    if (e == nullptr || this->DB == nullptr || this->DB->get_ListCC() == nullptr)
        return 0.0;
    double ngayCong = 0.0;
    string mnv = e->get_mnv();
    Node<ChamCong> *p = this->DB->get_ListCC()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_NV() != nullptr)
        {
            if (p->Data->get_NV()->get_mnv() == mnv &&
                p->Data->get_Ngay().get_month() == thang &&
                p->Data->get_Ngay().get_year() == nam)
            {
                int tt = p->Data->get_TrangThai();
                if (tt == 1) // 1: Có mặt (1 công)
                {
                    ngayCong += 1.0;
                }
                else if (tt == 2) // 2: Nửa công (0.5 công)
                {
                    ngayCong += 0.5;
                }
                else if (tt == 3) // 3: Nghỉ có phép (0 công đi làm thực tế)
                {
                    // Nghỉ có phép không tính vào ngày công đi làm
                }
                else if (tt == 4) // 4: Nghỉ không phép (0 công)
                {
                    // Không tính
                }
                else if (tt == 5) // 5: Tăng ca / OT
                {
                    ngayCong += 1.0;
                    gioOT += p->Data->get_SoGio();
                }
            }
        }
        p = p->Next;
    }
    return ngayCong;
}

inline double QLNV::TinhGioLamThang(Employee *e, int thang, int nam, double &gioOT) const
{
    gioOT = 0.0;
    if (e == nullptr || this->DB == nullptr || this->DB->get_ListCC() == nullptr)
        return 0.0;
    double gioChuan = 0.0;
    string mnv = e->get_mnv();
    Node<ChamCong> *p = this->DB->get_ListCC()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && p->Data->get_NV() != nullptr)
        {
            if (p->Data->get_NV()->get_mnv() == mnv &&
                p->Data->get_Ngay().get_month() == thang &&
                p->Data->get_Ngay().get_year() == nam)
            {
                int tt = p->Data->get_TrangThai();
                if (tt == 1 || tt == 2) // 1: Có mặt / đúng giờ, 2: Ca ngắn / nửa ca
                {
                    gioChuan += p->Data->get_SoGio();
                }
                else if (tt == 5) // 5: Tăng ca (OT)
                {
                    gioOT += p->Data->get_SoGio();
                }
            }
        }
        p = p->Next;
    }
    return gioChuan;
}

inline long long QLNV::TinhLuongThang(Employee *e, int thang, int nam, double &cong_hoac_gio, double &gioOT, long long &tienOT) const
{
    cong_hoac_gio = 0.0;
    gioOT = 0.0;
    tienOT = 0;
    if (e == nullptr)
        return 0;

    long long lcbVal = this->get_LuongCoBan(e);
    if (lcbVal < 0)
        lcbVal = 0;

    if (e->get_LoaiNV() == "FullTime")
    {
        cong_hoac_gio = this->TinhNgayCongThang(e, thang, nam, gioOT);
    }
    else if (e->get_LoaiNV() == "PartTime")
    {
        cong_hoac_gio = this->TinhGioLamThang(e, thang, nam, gioOT);
    }

    return e->get_ThucLinh(lcbVal, cong_hoac_gio, gioOT, tienOT);
}

inline long long QLNV::TinhLuongThang(Employee *e, int thang, int nam) const
{
    double cong_hoac_gio = 0.0, gioOT = 0.0;
    long long tienOT = 0;
    return this->TinhLuongThang(e, thang, nam, cong_hoac_gio, gioOT, tienOT);
}

inline bool QLNV::ChamCongNhanVien(Employee *e, const Date &d, int tt, double gio, const string &gc)
{
    if (e == nullptr)
        throw string("Lỗi: Không tìm thấy nhân viên cần chấm công!");

    // Ràng buộc: chỉ cho chấm công tháng này (đến ngày hiện tại) và tháng trước, sau ngày hiện tại thì throw
    ChamCong::KiemTraNgayHopLe(d);

    ChamCong *cc = this->DB->FindCC(e->get_mnv(), d);
    if (cc != nullptr)
    {
        cc->set_TrangThai(tt);
        cc->set_SoGio(gio);
        cc->set_GhiChu(gc);
    }
    else
    {
        this->DB->Insert(new ChamCong(e, d, tt, gio, gc));
    }
    return true;
}

inline void QLNV::DongBoChamCong(int thang, int nam)
{
    if (this->DB == nullptr || this->DB->get_ListEmployee() == nullptr)
        return;
    Node<Employee> *p = this->DB->get_ListEmployee()->get_header()->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr)
        {
            if (p->Data->get_LoaiNV() == "FullTime")
            {
                FullTime *ft = dynamic_cast<FullTime *>(p->Data);
                if (ft != nullptr)
                {
                    double ot = 0.0;
                    double nc = this->TinhNgayCongThang(ft, thang, nam, ot);
                    ft->set_SoNgayCong(nc);
                }
            }
            else if (p->Data->get_LoaiNV() == "PartTime")
            {
                PartTime *pt = dynamic_cast<PartTime *>(p->Data);
                if (pt != nullptr)
                {
                    double ot = 0.0;
                    double gc = this->TinhGioLamThang(pt, thang, nam, ot);
                    pt->set_TimeWork(gc + ot);
                }
            }
        }
        p = p->Next;
    }
}

inline bool QLNV::DaChotLuongThang(int thang, int nam) const
{
    string pathFT = "data/BangLuong/BangLuong_FullTime/BL_FT_Thang_" + to_string(thang) + "_" + to_string(nam) + ".txt";
    string pathPT = "data/BangLuong/BangLuong_PartTime/BL_PT_Thang_" + to_string(thang) + "_" + to_string(nam) + ".txt";
    ifstream f1(pathFT.c_str());
    ifstream f2(pathPT.c_str());
    bool ok1 = f1.is_open();
    bool ok2 = f2.is_open();
    if (ok1)
        f1.close();
    if (ok2)
        f2.close();
    return ok1 && ok2;
}

inline bool QLNV::XuatBangLuongThang(int thang, int nam)
{
    if (this->DB == nullptr || this->DB->get_ListEmployee() == nullptr)
        return false;

    // 1. Đồng bộ lại dữ liệu chấm công trước khi xuất
    this->DongBoChamCong(thang, nam);

    // 2. Xuất Bảng Lương FullTime
    string pathFT = "data/BangLuong/BangLuong_FullTime/BL_FT_Thang_" + to_string(thang) + "_" + to_string(nam) + ".txt";
    ofstream outFT(pathFT.c_str());
    if (outFT.is_open())
    {
        outFT << "Mã NV\tHọ tên\tLương CB\tNgày công\tGiờ OT\tTiền OT\tThưởng\tPhụ cấp\tThực lĩnh\n";
        Node<Employee> *p = this->DB->get_ListEmployee()->get_header()->Next;
        while (p != nullptr)
        {
            if (p->Data != nullptr && p->Data->get_LoaiNV() == "FullTime")
            {
                FullTime *ft = dynamic_cast<FullTime *>(p->Data);
                if (ft != nullptr)
                {
                    double ngayCong = 0.0;
                    double gioOT = 0.0;
                    long long tienOT = 0;
                    long long thucLinh = this->TinhLuongThang(ft, thang, nam, ngayCong, gioOT, tienOT);
                    long long lcbVal = this->get_LuongCoBan(ft);
                    if (lcbVal < 0)
                        lcbVal = 0;
                    long long thuong = ft->get_Thuong();
                    long long phuCap = (ft->get_ChucVu() != nullptr) ? ft->get_ChucVu()->get_PhuCap() : 0;

                    outFT << ft->get_mnv() << "\t"
                          << ft->get_name() << "\t"
                          << lcbVal << "\t"
                          << ngayCong << "\t"
                          << gioOT << "\t"
                          << tienOT << "\t"
                          << thuong << "\t"
                          << phuCap << "\t"
                          << thucLinh << "\n";
                }
            }
            p = p->Next;
        }
        outFT.close();
    }

    // 3. Xuất Bảng Lương PartTime
    string pathPT = "data/BangLuong/BangLuong_PartTime/BL_PT_Thang_" + to_string(thang) + "_" + to_string(nam) + ".txt";
    ofstream outPT(pathPT.c_str());
    if (outPT.is_open())
    {
        outPT << "Mã NV\tHọ tên\tLương Giờ\tGiờ chuẩn\tGiờ OT\tTiền OT\tThưởng\tPhụ cấp\tThực lĩnh\n";
        Node<Employee> *p = this->DB->get_ListEmployee()->get_header()->Next;
        while (p != nullptr)
        {
            if (p->Data != nullptr && p->Data->get_LoaiNV() == "PartTime")
            {
                PartTime *pt = dynamic_cast<PartTime *>(p->Data);
                if (pt != nullptr)
                {
                    double gioChuan = 0.0;
                    double gioOT = 0.0;
                    long long tienOT = 0;
                    long long thucLinh = this->TinhLuongThang(pt, thang, nam, gioChuan, gioOT, tienOT);
                    long long luongGio = this->get_LuongCoBan(pt);
                    if (luongGio < 0)
                        luongGio = 0;
                    long long thuong = pt->get_Thuong();
                    long long phuCap = (pt->get_ChucVu() != nullptr) ? pt->get_ChucVu()->get_PhuCap() : 0;

                    outPT << pt->get_mnv() << "\t"
                          << pt->get_name() << "\t"
                          << luongGio << "\t"
                          << gioChuan << "\t"
                          << gioOT << "\t"
                          << tienOT << "\t"
                          << thuong << "\t"
                          << phuCap << "\t"
                          << thucLinh << "\n";
                }
            }
            p = p->Next;
        }
        outPT.close();
    }

    // 4. Lưu lại danh sách nhân viên đã cập nhật ngày công và giờ làm
    this->DB->SaveFileEmployee();
    return true;
}
