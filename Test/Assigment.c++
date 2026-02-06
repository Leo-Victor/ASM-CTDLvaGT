/*
 * ASSIGNMENT: QUAN LY NHAN SU
 * Mon: Cau truc du lieu va Giai thuat
 * Phien ban: FINAL - Da sua loi troi lenh & can chinh cot
 */

#include <stdio.h>   // Thu vien nhap xuat
#include <conio.h>  // Thu vien ho tro man hinh (co the bo neu khong dung)
#include <string.h> // Thu vien xu ly chuoi
#include <stdlib.h> // Thu vien cap phat bo nho, ham he thong

#define sl 100 // So luong nhan vien toi da trong danh sach

// ======================================================
// 1. KHAI BAO CAU TRUC DU LIEU
// ======================================================

// Cau truc ngay thang nam
struct Date {
    int ngay;
    int thang;
    int nam;
};
typedef struct Date date;

// Cau truc nhan vien
struct NhanVien {
    int msnv;             // Ma so nhan vien
    char ho[30];          // Ho (tang kich thuoc de tranh tran bo nho)
    char ten[20];         // Ten
    date namsinh;         // Nam sinh (kieu date)
    char noisinh[100];    // Noi sinh
    char diachi[200];     // Dia chi
    float luong;          // Luong
    date ngayvao;         // Ngay vao lam
};
typedef struct NhanVien nhanvien;

// Cau truc danh sach nhan vien
struct DanhSach {
    nhanvien a[sl]; // Mang nhan vien
    int n;          // So luong nhan vien hien co
};
typedef struct DanhSach danhsach;

// ======================================================
// 2. NGUYEN MAU HAM (Khai bao truoc)
// ======================================================

void clearBuffer();                 // Xoa bo nho dem stdin
void nhapngaythang(date &ntn);      // Nhap ngay thang nam
void xuatngaythang(date ntn);       // Xuat ngay thang nam
void nhap1nv(nhanvien &nv);         // Nhap thong tin 1 nhan vien
void xuat1nv(nhanvien nv);          // Xuat thong tin 1 nhan vien
void nhapdanhsach(danhsach &ds);    // Nhap danh sach nhan vien
void xuatdanhsachHeader();          // Xuat tieu de bang
void xuatdanhsach(danhsach ds);     // Xuat danh sach nhan vien
int timMSNV(danhsach ds, int ms);   // Tim nhan vien theo MSNV
int timLuong(danhsach ds, float LuongCanTim); // Tim nhan vien theo Luong
int timTen(danhsach ds, char *tenCanTim); // Tim nhan vien theo ten
void themnv(danhsach &ds);          // Them nhan vien
void xoanv(danhsach &ds, int ms);   // Xoa nhan vien
void sapxep(danhsach &ds);   
void capnhatnv(danhsach &ds);       // Sap xep theo luong

void menu();                        // Menu chinh

// ======================================================
// 3. HAM MAIN
// ======================================================

int main() {
    menu();   // Goi menu chinh
    return 0;
}

// ======================================================
// 4. DINH NGHIA CHI TIET CAC HAM
// ======================================================

void capnhatnv(danhsach &ds) {
    int ms;
    printf("Nhap MSNV can cap nhat: ");
    scanf("%d", &ms);
    clearBuffer();

    int vt = timMSNV(ds, ms);

    if (vt == -1) {
        printf("Khong tim thay nhan vien co MSNV %d!\n", ms);
        return;
    }

    printf("\nThong tin hien tai:\n");
    xuatdanhsachHeader();
    xuat1nv(ds.a[vt]);

    printf("\n--- Nhap lai thong tin nhan vien (MSNV GIU NGUYEN) ---\n");

    // Luu lai MSNV cu
    int msCu = ds.a[vt].msnv;

    // Nhap lai toan bo thong tin
    nhap1nv(ds.a[vt]);

    // Gan lai MSNV cu (khong cho thay doi)
    ds.a[vt].msnv = msCu;

    printf("Cap nhat thong tin thanh cong!\n");
}

// Ham xoa bo nho dem stdin
// Thay the an toan cho fflush(stdin)
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Ham nhap ngay thang nam
void nhapngaythang(date &ntn) {
    scanf("%d %d %d", &ntn.ngay, &ntn.thang, &ntn.nam);
}

// Ham xuat ngay thang nam theo dinh dang dd/mm/yyyy
void xuatngaythang(date ntn) {
    printf("%02d/%02d/%04d", ntn.ngay, ntn.thang, ntn.nam);
}

// Ham nhap thong tin 1 nhan vien
void nhap1nv(nhanvien &nv) {

    // Nhap MSNV va kiem tra nhap dung so
    printf("Nhap MSNV (vd: 101): ");
    while (scanf("%d", &nv.msnv) != 1) {
        printf(" -> Loi! Vui long chi nhap SO: ");
        clearBuffer();
    }
    clearBuffer(); // Xoa ky tu Enter

    // Nhap ho
    printf("Nhap Ho (vd: NguyenVan): ");
    scanf("%29s", nv.ho);

    // Nhap ten
    printf("Nhap Ten (vd: An): ");
    scanf("%19s", nv.ten);

    // Nhap nam sinh
    printf("Nhap Nam sinh (ngay thang nam): ");
    nhapngaythang(nv.namsinh);
    clearBuffer();

    // Nhap noi sinh (co khoang trang)
    printf("Nhap Noi sinh: ");
    fgets(nv.noisinh, sizeof(nv.noisinh), stdin);
    nv.noisinh[strcspn(nv.noisinh, "\n")] = 0;

    // Nhap dia chi
    printf("Nhap Dia chi: ");
    fgets(nv.diachi, sizeof(nv.diachi), stdin);
    nv.diachi[strcspn(nv.diachi, "\n")] = 0;

    // Nhap luong
    printf("Nhap Luong: ");
    while (scanf("%f", &nv.luong) != 1) {
        printf(" -> Loi! Luong phai la so. Nhap lai: ");
        clearBuffer();
    }

    // Nhap ngay vao lam
    printf("Nhap Ngay vao lam (ngay thang nam): ");
    nhapngaythang(nv.ngayvao);
    clearBuffer();
}

// Xuat tieu de bang danh sach
void xuatdanhsachHeader() {
    printf("\n%-10s %-15s %-10s %-15s %-15s\n",
           "MSNV", "Ho", "Ten", "Luong", "Nam Sinh");
    printf("------------------------------------------------------------------\n");
}

// Xuat thong tin 1 nhan vien
void xuat1nv(nhanvien nv) {
    printf("%-10d %-15s %-10s %-15.0f ",
           nv.msnv, nv.ho, nv.ten, nv.luong);
    xuatngaythang(nv.namsinh);
    printf("\n");
}

// Nhap danh sach nhan vien
void nhapdanhsach(danhsach &ds) {
    printf("\nNhap so luong nhan vien: ");
    while (scanf("%d", &ds.n) != 1 || ds.n <= 0) {
        printf(" -> So luong phai > 0. Nhap lai: ");
        clearBuffer();
    }
    clearBuffer();

    for (int i = 0; i < ds.n; i++) {
        printf("\n--- Nhap thong tin NV thu %d ---\n", i + 1);
        nhap1nv(ds.a[i]);
    }
}

// Xuat danh sach nhan vien
void xuatdanhsach(danhsach ds) {
    if (ds.n == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }
    xuatdanhsachHeader();
    for (int i = 0; i < ds.n; i++) {
        xuat1nv(ds.a[i]);
    }
}

// Tim nhan vien theo MSNV
int timMSNV(danhsach ds, int ms) {
    for (int i = 0; i < ds.n; i++) {
        if (ds.a[i].msnv == ms)
            return i;
    }
    return -1;
}

// Tim nhan vien theo MSNV
int timLuong(danhsach ds, float LuongCanTim) {
    for (int i = 0; i < ds.n; i++) {
        if (ds.a[i].luong == LuongCanTim)
            return i;
    }
    return -1;
}

// Tim nhan vien theo ten
int timTen(danhsach ds, char *tenCanTim) {
    for (int i = 0; i < ds.n; i++) {
        if (strcmp(ds.a[i].ten, tenCanTim) == 0)
            return i;
    }
    return -1;
}

// Them nhan vien
void themnv(danhsach &ds) {
    if (ds.n >= sl) {
        printf("Danh sach day!\n");
        return;
    }
    nhanvien nvMoi;
    nhap1nv(nvMoi);
    ds.a[ds.n] = nvMoi;
    ds.n++;
    printf("Them thanh cong!\n");
}

// Xoa nhan vien theo MSNV
void xoanv(danhsach &ds, int ms) {
    int vt = timMSNV(ds, ms);
    if (vt == -1) {
        printf("Khong tim thay!\n");
    } else {
        for (int i = vt; i < ds.n - 1; i++) {
            ds.a[i] = ds.a[i + 1];
        }
        ds.n--;
        printf("Da xoa!\n");
    }
}

// Sap xep danh sach theo luong giam dan
void sapxep(danhsach &ds) {
    for (int i = 0; i < ds.n - 1; i++) {
        for (int j = i + 1; j < ds.n; j++) {
            if (ds.a[i].luong < ds.a[j].luong) {
                nhanvien t = ds.a[i];
                ds.a[i] = ds.a[j];
                ds.a[j] = t;
            }
        }
    }
}


// Menu chinh
void menu() {
    danhsach ds;
    ds.n = 0;
    int chon, ms, vt;
    char ten[20];

    do {
        printf("\n--- MENU QUAN LY NHAN SU ---\n");
        printf("1. Nhap danh sach\n");
        printf("2. Xuat danh sach\n");
        printf("3. Them nhan vien\n");
        printf("4. Tim theo MSNV\n");
        printf("5. Tim theo Luong\n");
        printf("6. Tim theo Ten\n");
        printf("7. Sap xep theo luong\n");
        printf("8. Xoa theo MSNV\n");
        printf("9. Cap nhat thong tin nhan vien\n");
        printf("0. Thoat\n");
        printf("Chon: ");

        if (scanf("%d", &chon) != 1) {
            clearBuffer();
            chon = -1;
        }
        clearBuffer();

        switch (chon) {
        case 1: nhapdanhsach(ds); break;
        case 2: xuatdanhsach(ds); break;
        case 3: themnv(ds); break;
        case 4:
            printf("Nhap MSNV: ");
            scanf("%d", &ms);
            vt = timMSNV(ds, ms);
            if (vt != -1) xuat1nv(ds.a[vt]);
            else printf("Khong tim thay!\n");
            break;
        case 5:
            float luongCanTim;
            printf("Nhap Luong: ");
            scanf("%f", &luongCanTim);
            vt = timLuong(ds, luongCanTim);
            if (vt != -1) xuat1nv(ds.a[vt]);
            else printf("Khong tim thay!\n");
            break;
        case 6:
            printf("Nhap ten: ");
            scanf("%s", ten);
            vt = timTen(ds, ten);
            if (vt != -1) xuat1nv(ds.a[vt]);
            else printf("Khong tim thay!\n");
            break;
        case 7:
            sapxep(ds);
            xuatdanhsach(ds);
            break;
        case 8:
            printf("Nhap MSNV: ");
            scanf("%d", &ms);
            xoanv(ds, ms);
            break;
        case 9:
            capnhatnv(ds);
            break;
        case 0:
            printf("Thoat chuong trinh!\n");
            break;
        default:
            printf("Lua chon sai!\n");
        }
    } while (chon != 0);
}

