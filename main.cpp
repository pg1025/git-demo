
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include "PhongHoc.h"
#include "QuanLyLich.h"
#include "TietHoc.h"
#include "GiangVien.h"
#include "LopHocPhan.h"
#include "XepLich.h"

using namespace std;

vector<GiangVien> danhSachGV;
vector<TietHoc> danhSachTietHoc;
QuanLyLich quanLy;
vector<PhongHoc*> cacPhongDaCapPhat;
vector<LopHocPhan*> danhSachLopHocPhan;

XepTheoPhongPhuHop chienLuocPhong;
XepTheoGiangVien chienLuocGiangVien;
XepLich* boXepLich = &chienLuocPhong;

// Ham nhap so nguyen an toan
bool nhapSoNguyen(int &n) {
    string dong;

    // Doc toan bo mot dong nguoi dung nhap
    if (!getline(cin, dong)) {
        cout << "\nDa ket thuc nhap lieu!\n";
        exit(0);
    }

    // Tach du lieu de kiem tra
    stringstream ss(dong);
    string du;

    // Kiem tra co nhap duoc so nguyen khong
    if (!(ss >> n)) {
        cout << "Du lieu khong hop le! Vui long nhap so nguyen.\n";
        return false;
    }

    // Kiem tra co du lieu thua khong
    if (ss >> du) {
        cout << "Chi duoc nhap mot so nguyen!\n";
        return false;
    }

    return true;
}

// Doc mot dong khong rong, bo khoang trang o hai dau
string nhapDong(const string& nhac) {
    string s;
    while (true) {
        cout << nhac;
        if (!getline(cin, s)) exit(0);

        size_t dau = s.find_first_not_of(" \t\r");
        if (dau != string::npos) {
            size_t cuoi = s.find_last_not_of(" \t\r");
            return s.substr(dau, cuoi - dau + 1);
        }
        cout << "Khong duoc de trong!\n";
    }
}

// Them giang vien
void themGiangVien() {
    string ma, ten;

    ma = nhapDong("Nhap ma giang vien: ");

    // Kiem tra trung ma giang vien
    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            cout << "Ma giang vien da ton tai!\n";
            return;
        }
    }

    ten = nhapDong("Nhap ho ten giang vien: ");

    GiangVien gv(ma, ten);
    danhSachGV.push_back(gv);

    cout << "Them giang vien thanh cong!\n";
}

// Hien thi danh sach giang vien
void hienThiDanhSachGV() {
    if (danhSachGV.empty()) {
        cout << "Danh sach giang vien dang rong!\n";
        return;
    }

    cout << "\n===== DANH SACH GIANG VIEN =====\n";

    for (int i = 0; i < danhSachGV.size(); i++) {
        cout << "\nGiang vien thu " << i + 1 << ":\n";
        danhSachGV[i].hienThi();
    }
}

// Tim giang vien theo ma
void timGiangVien() {
    string ma;

    ma = nhapDong("Nhap ma giang vien can tim: ");

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            cout << "Tim thay giang vien:\n";
            danhSachGV[i].hienThi();
            return;
        }
    }

    cout << "Khong tim thay giang vien!\n";
}

// Xoa giang vien
void xoaGiangVien() {
    string ma;

    ma = nhapDong("Nhap ma giang vien can xoa: ");

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            // Khong cho xoa giang vien dang phu trach lop
            for (int j = 0; j < (int)danhSachLopHocPhan.size(); j++) {
                LopHocPhan* lop = danhSachLopHocPhan[j];
                if (lop->getGiangVien().getMaGV() == ma) {
                    cout << "Khong the xoa: giang vien dang phu trach lop "
                         << lop->getMaLop() << "!\n";
                    return;
                }
            }

            danhSachGV.erase(danhSachGV.begin() + i);
            cout << "Xoa giang vien thanh cong!\n";
            return;
        }
    }

    cout << "Khong tim thay giang vien!\n";
}

// Them lop hoc phan
void themLopHocPhan() {
    if (danhSachGV.empty()) {
        cout << "Can them giang vien truoc!\n";
        return;
    }

    if (danhSachTietHoc.empty()) {
        cout << "Can them tiet hoc truoc!\n";
        return;
    }

    string ma, ten;
    int siSo, loai, chonGV, chonTiet;

    cout << "\n===== THEM LOP HOC PHAN =====\n";

    ma = nhapDong("Nhap ma lop: ");

    // Kiem tra trung ma lop hoc phan
    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
        if (danhSachLopHocPhan[i]->getMaLop() == ma) {
            cout << "Ma lop hoc phan da ton tai!\n";
            return;
        }
    }

    ten = nhapDong("Nhap ten hoc phan: ");

    cout << "Nhap si so: ";
    if (!nhapSoNguyen(siSo)) return;

    if (siSo <= 0) {
        cout << "Si so khong hop le!\n";
        return;
    }

    cout << "\n1. Lop ly thuyet";
    cout << "\n2. Lop thuc hanh";
    cout << "\nChon loai lop: ";

    if (!nhapSoNguyen(loai)) return;

    if (loai != 1 && loai != 2) {
        cout << "Loai lop khong hop le!\n";
        return;
    }

    cout << "\n===== DANH SACH GIANG VIEN =====\n";

    for (int i = 0; i < danhSachGV.size(); i++) {
        cout << i + 1 << ". "
             << danhSachGV[i].getMaGV() << " - "
             << danhSachGV[i].getHoTen() << "\n";
    }

    cout << "Chon giang vien: ";
    if (!nhapSoNguyen(chonGV)) return;

    if (chonGV < 1 || chonGV > danhSachGV.size()) {
        cout << "Giang vien khong hop le!\n";
        return;
    }

    cout << "\n===== DANH SACH TIET HOC =====\n";

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        cout << "\nTiet hoc thu " << i + 1 << ":\n";
        danhSachTietHoc[i].hienThi();
    }

    cout << "Chon tiet hoc: ";
    if (!nhapSoNguyen(chonTiet)) return;

    if (chonTiet < 1 || chonTiet > danhSachTietHoc.size()) {
        cout << "Tiet hoc khong hop le!\n";
        return;
    }

    GiangVien gv = danhSachGV[chonGV - 1];
    TietHoc tiet = danhSachTietHoc[chonTiet - 1];

    LopHocPhan* lop = NULL;

    if (loai == 1) {
        lop = new LopLyThuyet(ma, ten, siSo, gv, tiet);
    } else {
        lop = new LopThucHanh(ma, ten, siSo, gv, tiet);
    }

    danhSachLopHocPhan.push_back(lop);

    cout << "Them lop hoc phan thanh cong!\n";
}

// Hien thi danh sach lop hoc phan
void hienThiDanhSachLopHocPhan() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Danh sach lop hoc phan dang rong!\n";
        return;
    }

    cout << "\n===== DANH SACH LOP HOC PHAN =====\n";

    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
        cout << "\nLop hoc phan thu " << i + 1 << ":\n";
        danhSachLopHocPhan[i]->hienThi();
        cout << "-----------------------------\n";
    }
}

// Kiem tra phong phu hop
void kiemTraPhongPhuHop() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    if (cacPhongDaCapPhat.empty()) {
        cout << "Chua co phong hoc!\n";
        return;
    }

    hienThiDanhSachLopHocPhan();

    int chon;

    cout << "Nhap so thu tu lop hoc phan can kiem tra: ";
    if (!nhapSoNguyen(chon)) return;

    if (chon < 1 || chon > danhSachLopHocPhan.size()) {
        cout << "Lua chon khong hop le!\n";
        return;
    }

    LopHocPhan* lop = danhSachLopHocPhan[chon - 1];
    bool timThay = false;

    cout << "\nCac phong phu hop:\n";

    for (int i = 0; i < cacPhongDaCapPhat.size(); i++) {
        PhongHoc* phong = cacPhongDaCapPhat[i];

        if (lop->kiemTraXep(*phong)) {
            cout << "Ma phong: " << phong->getMaPhong()
                 << " | Loai phong: " << phong->loaiPhong()
                 << " | Suc chua: " << phong->sucChua() << "\n";

            timThay = true;
        }
    }

    if (!timThay) {
        cout << "Khong co phong nao phu hop!\n";
    }
}
// Xep phong hoc thu cong de kiem thu xung dot
void xepPhongThuCong() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    if (cacPhongDaCapPhat.empty()) {
        cout << "Chua co phong hoc!\n";
        return;
    }

    cout << "\n===== DANH SACH LOP HOC PHAN =====\n";

    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
        if (danhSachLopHocPhan[i] == NULL) continue;

        cout << i + 1 << ". "
             << danhSachLopHocPhan[i]->getMaLop()
             << " - "
             << danhSachLopHocPhan[i]->getTenHocPhan()
             << " | Phong hien tai: "
             << (danhSachLopHocPhan[i]->getMaPhong().empty()
                 ? "Chua xep"
                 : danhSachLopHocPhan[i]->getMaPhong())
             << "\n";
    }

    int chonLop;

    cout << "\nChon lop hoc phan can xep phong: ";
    if (!nhapSoNguyen(chonLop)) return;

    if (chonLop < 1 ||
        chonLop > danhSachLopHocPhan.size() ||
        danhSachLopHocPhan[chonLop - 1] == NULL) {
        cout << "Lop hoc phan khong hop le!\n";
        return;
    }

    cout << "\n===== DANH SACH PHONG HOC =====\n";

    for (int i = 0; i < cacPhongDaCapPhat.size(); i++) {
        if (cacPhongDaCapPhat[i] == NULL) continue;

        cout << i + 1 << ". "
             << cacPhongDaCapPhat[i]->getMaPhong()
             << " | Loai: "
             << cacPhongDaCapPhat[i]->loaiPhong()
             << " | Suc chua: "
             << cacPhongDaCapPhat[i]->sucChua()
             << "\n";
    }

    int chonPhong;

    cout << "\nChon phong muon gan: ";
    if (!nhapSoNguyen(chonPhong)) return;

    if (chonPhong < 1 ||
        chonPhong > cacPhongDaCapPhat.size() ||
        cacPhongDaCapPhat[chonPhong - 1] == NULL) {
        cout << "Phong hoc khong hop le!\n";
        return;
    }

    LopHocPhan* lop = danhSachLopHocPhan[chonLop - 1];
    PhongHoc* phong = cacPhongDaCapPhat[chonPhong - 1];

    // Gan phong thu cong, khong kiem tra xung dot
    lop->setMaPhong(phong->getMaPhong());

    cout << "\nDa gan phong thanh cong!\n";
    cout << "Lop: " << lop->getMaLop() << "\n";
    cout << "Phong: " << phong->getMaPhong() << "\n";

    cout << "\nLuu y: Day la chuc nang gan phong thu cong de kiem thu.\n";
    cout << "Hay su dung chuc nang kiem tra tat ca xung dot "
         << "de phat hien loi.\n";
}
// Xem thoi khoa bieu theo giang vien
void hienThiThoiKhoaBieuTheoGiangVien() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    string maGV;

    maGV = nhapDong("Nhap ma giang vien: ");

    inThoiKhoaBieuTheoGiangVien(danhSachLopHocPhan, maGV);
}

// Xem thoi khoa bieu theo phong
void hienThiThoiKhoaBieuTheoPhong() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    string maPhong;

    maPhong = nhapDong("Nhap ma phong can xem: ");

    quanLy.inLichTheoPhong(danhSachLopHocPhan, maPhong);
}

// Xem thoi khoa bieu theo ngay
void hienThiThoiKhoaBieuTheoNgay() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    string ngay = nhapDong("Nhap ngay can xem (VD: Thu 2): ");
    quanLy.inLichTheoNgay(danhSachLopHocPhan, ngay);
}

// Menu thoi khoa bieu
void menuThoiKhoaBieu() {
    int chon = -1;

    do {
        cout << "\n===== HIEN THI THOI KHOA BIEU =====\n";
        cout << "1. Xem theo giang vien\n";
        cout << "2. Xem theo phong hoc\n";
        cout << "3. Kiem tra trung lich giang vien\n";
        cout << "4. Kiem tra tat ca xung dot\n";
        cout << "5. Xem theo ngay\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        if (!nhapSoNguyen(chon)) continue;

        switch (chon) {
            case 1:
                hienThiThoiKhoaBieuTheoGiangVien();
                break;

            case 2:
                hienThiThoiKhoaBieuTheoPhong();
                break;

            case 3:
                quanLy.kiemTraTrungGiangVien(danhSachLopHocPhan);
                break;

            case 4:
                quanLy.kiemTraTatCaXungDot(danhSachLopHocPhan);
                break;

            case 5:
                hienThiThoiKhoaBieuTheoNgay();
                break;

            case 0:
                break;

            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}
// Tao lop hoc phan mau
void taoLopHocPhanMau() {
    if (!danhSachLopHocPhan.empty()) {
        cout << "Danh sach lop hoc phan da co du lieu!\n";
        return;
    }

    taoDuLieuLopHocPhanMau(danhSachGV, danhSachLopHocPhan);
}

// Menu lop hoc phan
void menuLopHocPhan() {
    int chon = -1;

    do {
        cout << "\n===== QUAN LY LOP HOC PHAN =====\n";
        cout << "1. Them lop hoc phan\n";
        cout << "2. Hien thi danh sach lop hoc phan\n";
        cout << "3. Kiem tra phong hoc phu hop\n";
        cout << "4. Tao du lieu lop hoc phan mau\n";
        cout << "5. Xep phong thu cong (kiem thu xung dot)\n";
        cout << "0. Quay lai\n";
        cout << "Nhap lua chon: ";

        if (!nhapSoNguyen(chon)) continue;

        switch (chon) {
            case 1:
                themLopHocPhan();
                break;
            case 2:
                hienThiDanhSachLopHocPhan();
                break;
            case 3:
                kiemTraPhongPhuHop();
                break;
            case 4:
                taoLopHocPhanMau();
                break;
            case 5:
            	xepPhongThuCong();
            	break;
            case 0:
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// Them tiet hoc
void themTietHoc() {
    TietHoc tiet;
    tiet.nhap();

    // Kiem tra trung tiet hoc
    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        if (danhSachTietHoc[i] == tiet) {
            cout << "Tiet hoc da ton tai!\n";
            return;
        }
    }

    danhSachTietHoc.push_back(tiet);
    cout << "Them tiet hoc thanh cong!\n";
}

// Hien thi danh sach tiet hoc
void hienThiDanhSachTietHoc() {
    if (danhSachTietHoc.empty()) {
        cout << "Danh sach tiet hoc dang rong!\n";
        return;
    }

    cout << "\n===== DANH SACH TIET HOC =====\n";

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        cout << "\nTiet hoc thu " << i + 1 << ":\n";
        danhSachTietHoc[i].hienThi();
    }
}

// Them phong hoc
void themPhongHoc() {
    if (cacPhongDaCapPhat.size() >= MAX_PHONG) {
        cout << "Danh sach phong hoc da day!\n";
        return;
    }

    string ma;
    int sucChua = 0, loai;

    cout << "\n===== THEM PHONG HOC =====\n";
    ma = nhapDong("Nhap ma phong: ");

    // Kiem tra trung ma phong
    for (int i = 0; i < cacPhongDaCapPhat.size(); i++) {
        if (cacPhongDaCapPhat[i]->getMaPhong() == ma) {
            cout << "Ma phong da ton tai!\n";
            return;
        }
    }

    do {
        cout << "Nhap suc chua: ";

        if (!nhapSoNguyen(sucChua)) {
            sucChua = 0;
            continue;
        }

        if (sucChua <= 0) {
            cout << "Suc chua phai lon hon 0!\n";
        }

    } while (sucChua <= 0);

    cout << "\nChon loai phong:\n";
    cout << "1. Phong ly thuyet\n";
    cout << "2. Phong may\n";
    cout << "3. Phong may chuyen dung\n";
    cout << "4. Phong thi nghiem\n";
    cout << "Nhap lua chon: ";

    if (!nhapSoNguyen(loai)) return;

    PhongHoc* p = NULL;

    switch (loai) {
        case 1:
            p = new PhongLyThuyet(ma, sucChua);
            break;
        case 2:
            p = new PhongMay(ma, sucChua);
            break;
        case 3:
            p = new PhongMayChuyenDung(ma, sucChua);
            break;
        case 4:
            p = new PhongThiNghiem(ma, sucChua);
            break;
        default:
            cout << "Loai phong khong hop le!\n";
            return;
    }

    quanLy.themPhong(p);
    cacPhongDaCapPhat.push_back(p);

    cout << "Them phong hoc thanh cong!\n";
}

// Hien thi danh sach phong hoc
void hienThiDanhSachPhong() {
    cout << "\n===== DANH SACH PHONG HOC =====\n";
    quanLy.hienThiDanhSachPhong();
}

// Menu phong hoc
void menuPhongHoc() {
    int chon = -1;

    do {
        cout << "\n===== QUAN LY PHONG HOC =====\n";
        cout << "1. Them phong hoc\n";
        cout << "2. Hien thi danh sach phong hoc\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Nhap lua chon: ";

        if (!nhapSoNguyen(chon)) continue;

        switch (chon) {
            case 1:
                themPhongHoc();
                break;
            case 2:
                hienThiDanhSachPhong();
                break;
            case 0:
                cout << "Quay lai menu chinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// Chon chien luoc xep lich
void chonChienLuocXepLich() {
    int chon = -1;

    cout << "\n===== CHON CHIEN LUOC XEP LICH =====\n";
    cout << "1. Uu tien phong phu hop\n";
    cout << "2. Uu tien lich giang vien\n";
    cout << "0. Quay lai\n";
    cout << "Lua chon: ";

    if (!nhapSoNguyen(chon)) return;

    switch (chon) {
        case 1:
            boXepLich = &chienLuocPhong;
            cout << "Da chon chien luoc uu tien phong phu hop!\n";
            break;
        case 2:
            boXepLich = &chienLuocGiangVien;
            cout << "Da chon chien luoc uu tien lich giang vien!\n";
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le!\n";
    }
}

// Hien thi menu chinh
void hienThiMenu() {
    cout << "\n========== QUAN LY THOI KHOA BIEU ==========\n";
    cout << "1. Quan ly giang vien\n";
    cout << "2. Quan ly phong hoc\n";
    cout << "3. Quan ly tiet hoc\n";
    cout << "4. Quan ly lop hoc phan\n";
    cout << "5. Chon chien luoc xep lich\n";
    cout << "6. Thuc hien xep lich\n";
    cout << "7. Tra cuu thoi khoa bieu\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "============================================\n";
    cout << "Nhap lua chon: ";
}

// Menu giang vien
void menuGiangVien() {
    int chon = -1;

    do {
        cout << "\n===== QUAN LY GIANG VIEN =====\n";
        cout << "1. Them giang vien\n";
        cout << "2. Hien thi danh sach giang vien\n";
        cout << "3. Tim giang vien theo ma\n";
        cout << "4. Xoa giang vien theo ma\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Nhap lua chon: ";

        if (!nhapSoNguyen(chon)) continue;

        switch (chon) {
            case 1:
                themGiangVien();
                break;
            case 2:
                hienThiDanhSachGV();
                break;
            case 3:
                timGiangVien();
                break;
            case 4:
                xoaGiangVien();
                break;
            case 0:
                cout << "Quay lai menu chinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// Menu tiet hoc
void menuTietHoc() {
    int chon = -1;

    do {
        cout << "\n===== QUAN LY TIET HOC =====\n";
        cout << "1. Them tiet hoc\n";
        cout << "2. Hien thi danh sach tiet hoc\n";
        cout << "0. Quay lai menu chinh\n";
        cout << "Nhap lua chon: ";

        if (!nhapSoNguyen(chon)) continue;

        switch (chon) {
            case 1:
                themTietHoc();
                break;
            case 2:
                hienThiDanhSachTietHoc();
                break;
            case 0:
                cout << "Quay lai menu chinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// Thuc hien xep lich
void thucHienXepLich() {
    if (danhSachLopHocPhan.empty()) {
        cout << "Chua co lop hoc phan!\n";
        return;
    }

    if (cacPhongDaCapPhat.empty()) {
        cout << "Chua co phong hoc!\n";
        return;
    }

    int tongLop = danhSachLopHocPhan.size();
    int soLopXet = (tongLop > MAX_LOP) ? MAX_LOP : tongLop;

    int soLopDaXep = boXepLich->xepLich(
        danhSachLopHocPhan,
        cacPhongDaCapPhat
    );

    cout << "\nDa xep duoc " << soLopDaXep
         << "/" << soLopXet << " lop.\n";

    if (tongLop > MAX_LOP) {
        cout << "Luu y: Chi xu ly " << MAX_LOP
             << " lop dau tien.\n";
    }

    cout << "\nDanh sach lop chua xep duoc:\n";
    quanLy.inLopChuaXep(danhSachLopHocPhan);
}

// Ham main
int main() {
    int luaChon = -1;

    do {
        hienThiMenu();

        if (!nhapSoNguyen(luaChon)) continue;

        switch (luaChon) {
    		case 1:
        		menuGiangVien();
        		break;

    		case 2:
        		menuPhongHoc();
        		break;

    		case 3:
        		menuTietHoc();
        		break;

    		case 4:
        		menuLopHocPhan();
        		break;

    		case 5:
        		chonChienLuocXepLich();
        		break;

    		case 6:
        		thucHienXepLich();
        		break;

    		case 7:
        		menuThoiKhoaBieu();
        		break;

    		case 0:
        		cout << "Thoat chuong trinh!\n";
        		break;

    		default:
        		cout << "Lua chon khong hop le!\n";
		}

    } while (luaChon != 0);

    for (int i = 0; i < danhSachLopHocPhan.size(); i++) {
        delete danhSachLopHocPhan[i];
    }

    danhSachLopHocPhan.clear();

    for (int i = 0; i < cacPhongDaCapPhat.size(); i++) {
        delete cacPhongDaCapPhat[i];
    }

    cacPhongDaCapPhat.clear();

    return 0;
}


