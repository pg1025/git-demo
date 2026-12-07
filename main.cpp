#include <iostream>
#include <string>
#include "TietHoc.h"
#include "GiangVien.h"
#include<vector>
vector<GiangVien> danhSachGV;
vector<TietHoc> danhSachTietHoc;
using namespace std;
// Them giang vien
void themGiangVien() {
    string ma, ten;

    cout << "Nhap ma giang vien: ";
    cin >> ws;
    getline(cin, ma);

    cout << "Nhap ho ten giang vien: ";
    getline(cin, ten);

    GiangVien gv(ma, ten);
    danhSachGV.push_back(gv);

    cout << "Them giang vien thanh cong!" << endl;
}

// Hien thi danh sach giang vien
void hienThiDanhSachGV() {
    if (danhSachGV.empty()) {
        cout << "Danh sach giang vien dang rong!" << endl;
        return;
    }

    cout << "\n===== DANH SACH GIANG VIEN =====" << endl;

    for (int i = 0; i < danhSachGV.size(); i++) {
        cout << "\nGiang vien thu " << i + 1 << ":" << endl;
        danhSachGV[i].hienThi();
    }
}

// Tim giang vien theo ma
void timGiangVien() {
    string ma;
    cout << "Nhap ma giang vien can tim: ";
    cin >> ws;
    getline(cin, ma);

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            cout << "Tim thay giang vien:" << endl;
            danhSachGV[i].hienThi();
            return;
        }
    }

    cout << "Khong tim thay giang vien!" << endl;
}
void xoaGiangVien() {
    string ma;

    cout << "Nhap ma giang vien can xoa: ";
    cin >> ws;
    getline(cin, ma);

    for (int i = 0; i < danhSachGV.size(); i++) {
        if (danhSachGV[i].getMaGV() == ma) {
            danhSachGV.erase(danhSachGV.begin() + i);
            cout << "Xoa giang vien thanh cong!" << endl;
            return;
        }
    }

    cout << "Khong tim thay giang vien!" << endl;
}
// Them tiet hoc
void themTietHoc() {
    TietHoc tiet;
    tiet.nhap();

    bool biTrung = false;

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        if (tiet.trungTiet(danhSachTietHoc[i])) {
            biTrung = true;
            break;
        }
    }

    if (biTrung) {
        cout << "Tiet hoc bi trung voi lich da co!" << endl;
    } else {
        danhSachTietHoc.push_back(tiet);
        cout << "Them tiet hoc thanh cong!" << endl;
    }
}

// Hien thi danh sach tiet hoc
void hienThiDanhSachTietHoc() {
    if (danhSachTietHoc.empty()) {
        cout << "Danh sach tiet hoc dang rong!" << endl;
        return;
    }

    cout << "\n===== DANH SACH TIET HOC =====" << endl;

    for (int i = 0; i < danhSachTietHoc.size(); i++) {
        cout << "\nTiet hoc thu " << i + 1 << ":" << endl;
        danhSachTietHoc[i].hienThi();
    }
}
void hienThiMenu() {
    cout << "\n========== QUAN LY THOI KHOA BIEU ==========" << endl;
    cout << "1. Quan ly phong hoc" << endl;
    cout << "2. Quan ly lop hoc phan" << endl;
    cout << "3. Quan ly giang vien" << endl;
    cout << "4. Xep lich hoc" << endl;
    cout << "5. Hien thi thoi khoa bieu" << endl;
    cout << "0. Thoat chuong trinh" << endl;
    cout << "============================================" << endl;
    cout << "Nhap lua chon: ";
}
void menuGiangVien() {
    int chon;

    do {
        cout << "\n===== QUAN LY GIANG VIEN =====" << endl;
        cout << "1. Them giang vien" << endl;
        cout << "2. Hien thi danh sach giang vien" << endl;
        cout << "3. Tim giang vien theo ma" << endl;
        cout << "4. Xoa giang vien theo ma" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Nhap lua chon: ";

        cin >> chon;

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
                cout << "Quay lai menu chinh!" << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (chon != 0);
}
void menuTietHoc() {
    int chon;

    do {
        cout << "\n===== QUAN LY TIET HOC =====" << endl;
        cout << "1. Them tiet hoc" << endl;
        cout << "2. Hien thi danh sach tiet hoc" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Nhap lua chon: ";

        cin >> chon;

        switch (chon) {
            case 1:
                themTietHoc();
                break;

            case 2:
                hienThiDanhSachTietHoc();
                break;

            case 0:
                cout << "Quay lai menu chinh!" << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (chon != 0);
}
int main() {
    int luaChon;

    do {
        hienThiMenu();
        cin >> luaChon;

        switch (luaChon) {
            case 1:
                cout << "Chuc nang quan ly phong hoc." << endl;
                break;

            case 2:
                cout << "Chuc nang quan ly lop hoc phan." << endl;
                break;

            case 3:
                menuGiangVien();
                break;

            case 4:
             	menuTietHoc();
                break;

            case 5:
                cout << "Chuc nang hien thi thoi khoa bieu." << endl;
                break;

            case 0:
                cout << "Dang thoat chuong trinh..." << endl;
                break;

            default:
                cout << "Lua chon khong hop le!" << endl;
        }

    } while (luaChon != 0);

    return 0;
}
