#ifndef XEPLICH_H
#define XEPLICH_H

#include <vector>
using namespace std;

class LopHocPhan;
class PhongHoc;

const int MAX_LOP = 100;

// Xep phong cho cac lop hoc phan bang thuat toan to mau do thi
// - Moi lop hoc phan la mot dinh
// - Hai lop trung gio hoc thi noi bang mot canh
// - Moi phong hoc la mot mau (hai lop co canh noi khong duoc cung phong)
class XepLich {
private:
    bool xungDot[MAX_LOP][MAX_LOP];  // xungDot[i][j] = true: lop i va lop j trung gio
    int mau[MAX_LOP];                // mau[i] = vi tri phong cua lop i (-1 la chua xep)
    int soLop;

    // Tao do thi xung dot tu danh sach lop
    void taoDoThi(const vector<LopHocPhan*>& dsLop);

    // Kiem tra lop i co the dung phong p khong (khong trung voi lop da xep)
    bool phongDungDuoc(int i, int p) const;

public:
    XepLich();

    // Xep phong cho tat ca cac lop, tra ve so lop xep duoc
    int xepLich(const vector<LopHocPhan*>& dsLop,
                const vector<PhongHoc*>& dsPhong);
};

#endif
