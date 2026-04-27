#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 1. Khai báo cấu trúc dữ liệu theo yêu cầu
struct Ngay {
    int ngay, thang, nam;
};

struct SinhVien {
    char maSV[8];
    char hoTen[50];
    int gioiTinh; // 1: Nam, 0: Nu
    struct Ngay ngaySinh;
    char diaChi[100];
    char lop[12];
    char khoa[7];
};

struct Node {
    struct SinhVien data;
    struct Node *link;
};

struct List {
    struct Node *first;
    struct Node *last;
};

// Hàm khởi tạo danh sách rỗng
void init(struct List *L) {
    L->first = L->last = NULL;
}

// Hàm so sánh ngày sinh
int laCungNgaySinh(struct Ngay n1, struct Ngay n2) {
    return (n1.ngay == n2.ngay && n1.thang == n2.thang && n1.nam == n2.nam);
}

// Hàm nhập thông tin 1 sinh viên
struct SinhVien nhapMotSV() {
    struct SinhVien sv;
    printf("Ma SV: "); fflush(stdin); gets(sv.maSV);
    printf("Ho ten: "); gets(sv.hoTen);
    printf("Gioi tinh (1-Nam, 0-Nu): "); scanf("%d", &sv.gioiTinh);
    printf("Ngay sinh (ngay thang nam): ");
    scanf("%d %d %d", &sv.ngaySinh.ngay, &sv.ngaySinh.thang, &sv.ngaySinh.nam);
    printf("Dia chi: "); fflush(stdin); gets(sv.diaChi);
    printf("Lop: "); gets(sv.lop);
    printf("Khoa: "); gets(sv.khoa);
    return sv;
}

// Yeu cau 2: Them SV vao danh sach da sap xep tang dan theo maSV
void insertSorted(struct List *L, struct SinhVien sv) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = sv;
    newNode->link = NULL;

    if (L->first == NULL || strcmp(sv.maSV, L->first->data.maSV) < 0) {
        newNode->link = L->first;
        L->first = newNode;
        if (L->last == NULL) L->last = newNode;
    } else {
        struct Node *p = L->first;
        while (p->link != NULL && strcmp(p->link->data.maSV, sv.maSV) < 0) {
            p = p->link;
        }
        newNode->link = p->link;
        p->link = newNode;
        if (newNode->link == NULL) L->last = newNode;
    }
}

// Yeu cau 3: In SV cung ngay sinh
void inSVCungNgaySinh(struct List L) {
    struct Node *p = L.first;
    int timThay = 0;
    while (p != NULL) {
        struct Node *q = p->link;
        while (q != NULL) {
            if (laCungNgaySinh(p->data.ngaySinh, q->data.ngaySinh)) {
                printf("- %s va %s trung ngay sinh (%02d/%02d/%d)\n", 
                       p->data.hoTen, q->data.hoTen, p->data.ngaySinh.ngay, p->data.ngaySinh.thang, p->data.ngaySinh.nam);
                timThay = 1;
            }
            q = q->link;
        }
        p = p->link;
    }
    if (!timThay) printf("Khong tim thay sinh vien cung ngay sinh\n");
}

// Yeu cau 4: Loai bo SV cung ngay sinh
void xoaSVCungNgaySinh(struct List *L) {
    struct Node *p = L->first;
    while (p != NULL) {
        struct Node *prev = p;
        struct Node *q = p->link;
        while (q != NULL) {
            if (laCungNgaySinh(p->data.ngaySinh, q->data.ngaySinh)) {
                struct Node *temp = q;
                prev->link = q->link;
                if (temp == L->last) L->last = prev;
                q = q->link;
                free(temp);
            } else {
                prev = q;
                q = q->link;
            }
        }
        p = p->link;
    }
}

void inDanhSach(struct List L) {
    struct Node *p = L.first;
    while (p != NULL) {
        printf("[%s] %s\n", p->data.maSV, p->data.hoTen);
        p = p->link;
    }
}

int main() {
    struct List ds;
    init(&ds);
    int n;
    printf("Nhap so luong SV: ");
    scanf("%d", &n);
    for(int i = 0; i < n; i++) {
        printf("\nNhap SV thu %d:\n", i+1);
        insertSorted(&ds, nhapMotSV());
    }

    printf("\n--- Danh sach sau khi sap xep ---\n");
    inDanhSach(ds);

    printf("\n--- Tim SV cung ngay sinh ---\n");
    inSVCungNgaySinh(ds);

    printf("\n--- Xoa SV cung ngay sinh va in lai ---\n");
    xoaSVCungNgaySinh(&ds);
    inDanhSach(ds);

    return 0;
}
