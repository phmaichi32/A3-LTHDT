#include "LichSu.h"

#include <iostream>

#include "TienIch.h"

using namespace std;

LichSu::LichSu() : demMaGiaoDich(1) {}

void LichSu::themGiaoDich(unique_ptr<GiaoDich> gd) {
    if (gd == nullptr) {
        throw LoiNghiepVu("GIAO_DICH_RONG", "Khong the luu giao dich rong vao lich su.");
    }

    gd->datMaGiaoDich(demMaGiaoDich);
    demMaGiaoDich++;

    // Lay con tro tho truoc khi chuyen quyen so huu unique_ptr vao vector
    GiaoDich* conTro = gd.get();
    danhSach.push_back(move(gd));
    nganXepHoanTac.push(conTro);
}

long long LichSu::hoanTacGanNhat() {
    if (nganXepHoanTac.empty()) {
        throw LoiNghiepVu("KHONG_CO_GIAO_DICH", "Chua co giao dich nao de hoan tac.");
    }

    GiaoDich* gdGanNhat = nganXepHoanTac.top();

    // Goi da hinh: tu dong chay dung ham hoanTac() cua Nap / Rut / Chuyen
    gdGanNhat->hoanTac();

    // Chi danh dau va xoa khoi ngan xep sau khi hoanTac() thanh cong
    gdGanNhat->danhDauDaHoanTac();
    nganXepHoanTac.pop();

    return -gdGanNhat->bienDongTongHeThong();
}

void LichSu::hienThiTatCa() const {
    if (danhSach.empty()) {
        cout << "Chua co giao dich nao trong lich su.\n";
        return;
    }

    cout << "\n========== LICH SU GIAO DICH ==========\n";
    for (const unique_ptr<GiaoDich>& gd : danhSach) {
        cout << *gd << "\n";
    }
    cout << "---------------------------------------\n";
    cout << "Tong so giao dich: " << danhSach.size()
         << " | Co the hoan tac: " << nganXepHoanTac.size() << "\n";
}

void LichSu::hienThiTheoVi(const string& maVi) const {
    bool timThay = false;

    cout << "\n--- Cac giao dich cua vi " << maVi << " ---\n";
    for (const unique_ptr<GiaoDich>& gd : danhSach) {
        if (gd->coLienQuanDenVi(maVi)) {
            cout << *gd << "\n";
            timThay = true;
        }
    }

    if (!timThay) {
        cout << "Vi nay chua phat sinh giao dich nao.\n";
    }
}

int LichSu::soGiaoDichCoTheHoanTac() const {
    return static_cast<int>(nganXepHoanTac.size());
}

int LichSu::tongSoGiaoDich() const {
    return static_cast<int>(danhSach.size());
}
