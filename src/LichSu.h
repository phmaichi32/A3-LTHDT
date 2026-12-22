#ifndef LICH_SU_H
#define LICH_SU_H

#include <memory>
#include <stack>
#include <string>
#include <vector>

#include "GiaoDich.h"

// Lop quan ly lich su giao dich:
// - danhSach (vector<unique_ptr<GiaoDich>>) giu toan bo giao dich de xem lich su va sao ke
// - nganXepHoanTac (stack<GiaoDich*>) luu con tro den giao dich gan nhat de hoan tac theo LIFO
class LichSu {
private:
    std::vector<std::unique_ptr<GiaoDich>> danhSach;
    std::stack<GiaoDich*> nganXepHoanTac;
    int demMaGiaoDich;

public:
    LichSu();

    void themGiaoDich(std::unique_ptr<GiaoDich> gd);

    // Hoan tac giao dich nam tren dinh ngan xep.
    // Tra ve muc thay doi tong so du he thong do thao tac hoan tac gay ra.
    long long hoanTacGanNhat();

    void hienThiTatCa() const;
    void hienThiTheoVi(const std::string& maVi) const;

    int soGiaoDichCoTheHoanTac() const;
    int tongSoGiaoDich() const;
};

#endif
