#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} List;

// Tao node moi
Node* createNode(int x) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = x;
    p->prev = p->next = NULL;
    return p;
}

// Khoi tao danh sach rong
void initList(List* L) {
    L->head = L->tail = NULL;
}

// Them cuoi danh sach
void addTail(List* L, int x) {
    Node* p = createNode(x);
    if (L->head == NULL) {
        L->head = L->tail = p;
    } else {
        L->tail->next = p;
        p->prev = L->tail;
        L->tail = p;
    }
}

// Kiem tra so hoan hao
int isPerfect(int n) {
    if (n <= 1) return 0;
    int sum = 1, i;
    for (i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            sum += i;
            if (i * i != n) sum += n / i;
        }
    }
    return sum == n;
}

// 4.1 Nhap danh sach, dung khi nhap '#'
void nhapDanhSach(List* L) {
    initList(L);
    char s[50];

    while (1) {
        printf("Nhap so (hoac # de dung): ");
        scanf("%s", s);

        if (s[0] == '#') break;

        int x = atoi(s);
        addTail(L, x);
    }
}

// 4.2 Dem so hoan hao va vi tri
void demSoHoanHao(List L) {
    Node* p = L.head;
    int pos = 1, count = 0;

    printf("Cac so hoan hao o vi tri: ");
    while (p != NULL) {
        if (isPerfect(p->data)) {
            printf("%d ", pos);
            count++;
        }
        pos++;
        p = p->next;
    }

    printf("\nTong so hoan hao: %d\n", count);
}

// 4.3 Xoa tat ca so 0
void xoaSo0(List* L) {
    Node* p = L->head;

    while (p != NULL) {
        Node* tmp = p;
        p = p->next;

        if (tmp->data == 0) {
            if (tmp->prev) tmp->prev->next = tmp->next;
            else L->head = tmp->next;

            if (tmp->next) tmp->next->prev = tmp->prev;
            else L->tail = tmp->prev;

            free(tmp);
        }
    }
    printf("Da xoa tat ca so 0.\n");
}

// 4.4 Dem so = k & so chan/so le
void demBangK(List L) {
    int k; 
    printf("Nhap k: ");
    scanf("%d", &k);

    int count = 0;
    Node* p = L.head;

    while (p != NULL) {
        if (p->data == k) count++;
        p = p->next;
    }

    printf("So luong cac so = k: %d --> ", count);
    if (count % 2 == 0) printf("la so chan.\n");
    else printf("la so le.\n");
}

// 4.5 Trung binh cong so le duong
void tbcSoLeDuong(List L) {
    int sum = 0, cnt = 0;
    Node* p = L.head;

    while (p != NULL) {
        if (p->data > 0 && p->data % 2 == 1) {
            sum += p->data;
            cnt++;
        }
        p = p->next;
    }

    if (cnt == 0) printf("Khong co so le duong.\n");
    else printf("TBC cac so le duong = %.2f\n", (float)sum / cnt);
}

// 4.6 TBC cua cac so chia het cho k
void tbcChiaHetK(List L) {
    int k; 
    printf("Nhap k: ");
    scanf("%d", &k);

    int sum = 0, cnt = 0;
    Node* p = L.head;

    while (p != NULL) {
        if (p->data % k == 0) {
            sum += p->data;
            cnt++;
        }
        p = p->next;
    }

    if (cnt == 0) printf("Khong co so chia het cho k.\n");
    else printf("TBC = %.2f\n", (float)sum / cnt);
}

// In danh sach
void printList(List L) {
    Node* p = L.head;
    printf("Danh sach: ");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// MENU
int main() {
    List L;
    initList(&L);

    int choice;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Nhap danh sach\n");
        printf("2. Dem so hoan hao va vi tri\n");
        printf("3. Xoa tat ca so 0\n");
        printf("4. Dem so = k va kiem tra chan/le\n");
        printf("5. Tinh TBC so le duong\n");
        printf("6. Tinh TBC cac so chia het cho k\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: nhapDanhSach(&L); break;
            case 2: demSoHoanHao(L); break;
            case 3: xoaSo0(&L); break;
            case 4: demBangK(L); break;
            case 5: tbcSoLeDuong(L); break;
            case 6: tbcChiaHetK(L); break;
            case 0: break;
            default: printf("Lua chon sai.\n");
        }

        printList(L);

    } while (choice != 0);

    return 0;
}

