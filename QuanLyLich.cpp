#include "QuanLyLich.h"
#include "PhongHoc.h"
#include "LopHocPhan.h"
#include <iostream>

QuanLyLich::QuanLyLich() : soPhong(0) {
    for (int i = 0; i < MAX_PHONG; i++) dsPhong[i] = NULL;
}

PhongHoc* QuanLyLich::timPhong(const string& maPhong) const {
    for (int i = 0; i < soPhong; i++) {
        if (dsPhong[i] != NULL && dsPhong[i]->getMaPhong() == maPhong) return dsPhong[i];
    }
    return NULL;
}

void QuanLyLich::themPhong(PhongHoc* p) {
    if (p == NULL || soPhong >= MAX_PHONG) return;
    if (timPhong(p->getMaPhong()) != NULL) return;
    dsPhong[soPhong++] = p;
}

void QuanLyLich::hienThiDanhSachPhong() const {
    if (soPhong == 0) {
        cout << "Danh sach phong hoc dang rong!\n";
        return;
    }
    for (int i = 0; i < soPhong; i++) {
        cout << (i + 1) << ". " << dsPhong[i]->getMaPhong() << " | " << dsPhong[i]->loaiPhong() << " | Suc chua: " << dsPhong[i]->sucChua() << endl;
    }
}

void QuanLyLich::inMotLop(const LopHocPhan* lop) const {
    if (lop == NULL) return;
    const TietHoc& t = lop->getTietHoc();
    string phongText = lop->getMaPhong().empty() ? "Chua xep" : lop->getMaPhong();
    cout << lop->getMaLop() << " | " << lop->getTenHocPhan() << " | " << t.getNgayHoc() << " (" << t.getTietBatDau() << "-" << t.getTietKetThuc() << ") | GV: " << lop->getGiangVien().getHoTen() << " | Phong: " << phongText << endl;
}

void QuanLyLich::inLichTheoPhong(const vector<LopHocPhan*>& dsLop, const string& maPhong) const {
    if (timPhong(maPhong) == NULL) {
        cout << "Khong tim thay phong hoc!\n";
        return;
    }

    // Luu tam vao mang tinh de sap xep tang dan theo tiet hoc
    LopHocPhan* ketQua[100];
    int dem = 0;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] != NULL && dsLop[i]->getMaPhong() == maPhong && dem < 100) {
            ketQua[dem++] = dsLop[i];
        }
    }

    if (dem == 0) {
        cout << "Phong nay chua co lop nao!\n";
        return;
    }

    for (int i = 0; i < dem - 1; i++) {
        for (int j = i + 1; j < dem; j++) {
            if (ketQua[j]->getTietHoc() < ketQua[i]->getTietHoc()) {
                LopHocPhan* tam = ketQua[i];
                ketQua[i] = ketQua[j];
                ketQua[j] = tam;
            }
        }
    }

    for (int i = 0; i < dem; i++) inMotLop(ketQua[i]);
}

void QuanLyLich::inLichTheoNgay(const vector<LopHocPhan*>& dsLop, const string& ngay) const {
    bool co = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] != NULL && chuyenChuThuong(dsLop[i]->getTietHoc().getNgayHoc()) == chuyenChuThuong(ngay)) {
            inMotLop(dsLop[i]);
            co = true;
        }
    }
    if (!co) cout << "Khong co lop nao trong ngay nay!\n";
}

void QuanLyLich::inLopChuaXep(const vector<LopHocPhan*>& dsLop) const {
    bool co = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        if (dsLop[i] != NULL && dsLop[i]->getMaPhong().empty()) {
            inMotLop(dsLop[i]);
            co = true;
        }
    }
    if (!co) cout << "Tat ca lop da duoc xep phong!\n";
}

void QuanLyLich::kiemTraTrungGiangVien(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    int n = (int)dsLop.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dsLop[i] == NULL || dsLop[j] == NULL) continue;
            if (dsLop[i]->getGiangVien().getMaGV() == dsLop[j]->getGiangVien().getMaGV() && dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc())) {
                cout << "[TRUNG GV] " << dsLop[i]->getMaLop() << " va " << dsLop[j]->getMaLop() << endl;
                loi = true;
            }
        }
    }
    if (!loi) cout << "Khong trung lich giang vien.\n";
}

void QuanLyLich::kiemTraTrungPhong(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    int n = (int)dsLop.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dsLop[i] == NULL || dsLop[j] == NULL) continue;
            if (!dsLop[i]->getMaPhong().empty() && dsLop[i]->getMaPhong() == dsLop[j]->getMaPhong() && dsLop[i]->getTietHoc().trungTiet(dsLop[j]->getTietHoc())) {
                cout << "[TRUNG PHONG] " << dsLop[i]->getMaLop() << " va " << dsLop[j]->getMaLop() << endl;
                loi = true;
            }
        }
    }
    if (!loi) cout << "Khong trung phong hoc.\n";
}

void QuanLyLich::kiemTraVuotSucChua(const vector<LopHocPhan*>& dsLop) const {
    bool loi = false;
    for (int i = 0; i < (int)dsLop.size(); i++) {
        LopHocPhan* lop = dsLop[i];
        if (lop == NULL || lop->getMaPhong().empty()) continue;
        PhongHoc* p = timPhong(lop->getMaPhong());
        if (p != NULL && lop->getSiSo() > p->sucChua()) {
            cout << "[VUOT SUC CHUA] " << lop->getMaLop() << " (" << lop->getSiSo() << "/" << p->sucChua() << ")\n";
            loi = true;
        }
    }
    if (!loi) cout << "Khong co lop vuot suc chua.\n";
}

void QuanLyLich::kiemTraTatCaXungDot(const vector<LopHocPhan*>& dsLop) const {
    cout << "\n===== KIEM TRA XUNG DOT =====\n";
    kiemTraTrungPhong(dsLop);
    kiemTraTrungGiangVien(dsLop);
    kiemTraVuotSucChua(dsLop);
}
