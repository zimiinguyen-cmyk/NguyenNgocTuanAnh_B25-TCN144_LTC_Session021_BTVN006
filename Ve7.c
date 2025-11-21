#include <stdio.h>
#include <string.h>

struct Book {
    char id[20];
    char title[100];
    char author[50];
    float price;
    char category[50];
};

void inputBooks(struct Book books[], int *n) {
    int i;
    printf("Nhap so luong sach: ");
    scanf("%d", n);
    getchar();

    for (i = 0; i < *n; i++) {
        printf("Nhap sach %d:\n", i + 1);

        printf("Ma sach: ");
        fgets(books[i].id, 20, stdin);

        printf("Ten sach: ");
        fgets(books[i].title, 100, stdin);

        printf("Tac gia: ");
        fgets(books[i].author, 50, stdin);

        printf("Gia tien: ");
        scanf("%f", &books[i].price);
        getchar();

        printf("The loai: ");
        fgets(books[i].category, 50, stdin);

        printf("\n");
    }
}

void displayBooks(struct Book books[], int n) {
    int i;
    if (n == 0) {
        printf("Khong co sach de hien thi\n");
        return;
    }

    for (i = 0; i < n; i++) {
        printf("Sach %d:\n", i + 1);
        printf("Ma: %s", books[i].id);
        printf("Ten: %s", books[i].title);
        printf("Tac gia: %s", books[i].author);
        printf("Gia: %.2f\n", books[i].price);
        printf("The loai: %s\n", books[i].category);
    }
}

void addBookAtPosition(struct Book books[], int *n) {
    int pos, i;
    printf("Nhap vi tri muon chen: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 0 || pos > *n) {
        printf("Vi tri khong hop le\n");
        return;
    }

    for (i = *n; i > pos; i--) {
        books[i] = books[i - 1];
    }

    printf("Nhap thong tin sach moi:\n");

    printf("Ma sach: ");
    fgets(books[pos].id, 20, stdin);

    printf("Ten sach: ");
    fgets(books[pos].title, 100, stdin);

    printf("Tac gia: ");
    fgets(books[pos].author, 50, stdin);

    printf("Gia tien: ");
    scanf("%f", &books[pos].price);
    getchar();

    printf("The loai: ");
    fgets(books[pos].category, 50, stdin);

    (*n)++;
}

void deleteBookByID(struct Book books[], int *n) {
    char id[20];
    int i, j;

    printf("Nhap ma sach muon xoa: ");
    getchar();
    fgets(id, 20, stdin);

    for (i = 0; i < *n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            for (j = i; j < *n - 1; j++) {
                books[j] = books[j + 1];
            }
            (*n)--;
            printf("Xoa thanh cong\n");
            return;
        }
    }

    printf("Khong tim thay ma sach\n");
}

void updateBook(struct Book books[], int n) {
    char id[20];
    int i;

    printf("Nhap ma sach can cap nhat: ");
    getchar();
    fgets(id, 20, stdin);

    for (i = 0; i < n; i++) {
        if (strcmp(books[i].id, id) == 0) {
            printf("Nhap thong tin moi:\n");

            printf("Ten sach: ");
            fgets(books[i].title, 100, stdin);

            printf("Tac gia: ");
            fgets(books[i].author, 50, stdin);

            printf("Gia tien: ");
            scanf("%f", &books[i].price);
            getchar();

            printf("The loai: ");
            fgets(books[i].category, 50, stdin);

            printf("Cap nhat thanh cong\n");
            return;
        }
    }

    printf("Khong tim thay ma sach\n");
}

void sortBooks(struct Book books[], int n) {
    int choice, i, j;
    struct Book temp;

    printf("1. Sap xep tang dan\n");
    printf("2. Sap xep giam dan\n");
    printf("Nhap lua chon: ");
    scanf("%d", &choice);

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if ((choice == 1 && books[i].price > books[j].price) ||
                (choice == 2 && books[i].price < books[j].price)) {

                temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }

    printf("Sap xep thanh cong\n");
}

void searchByTitle(struct Book books[], int n) {
    char title[100];
    int i;

    printf("Nhap ten sach can tim: ");
    getchar();
    fgets(title, 100, stdin);

    for (i = 0; i < n; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Tim thay sach:\n");
            printf("Ma: %s", books[i].id);
            printf("Ten: %s", books[i].title);
            printf("Tac gia: %s", books[i].author);
            printf("Gia: %.2f\n", books[i].price);
            printf("The loai: %s\n", books[i].category);
            return;
        }
    }

    printf("Khong tim thay sach\n");
}

int main() {
    struct Book books[100];
    int n = 0;
    int choice;

    while (1) {
        printf("\nMENU\n");
        printf("1. Nhap so luong va thong tin sach\n");
        printf("2. Hien thi thong tin sach\n");
        printf("3. Them sach vao vi tri\n");
        printf("4. Xoa sach theo ma sach\n");
        printf("5. Cap nhat thong tin sach theo ma\n");
        printf("6. Sap xep sach theo gia\n");
        printf("7. Tim kiem sach theo ten\n");
        printf("8. Thoat\n");
        printf("Lua chon cua ban: ");

        scanf("%d", &choice);

        if (choice == 1) inputBooks(books, &n);
        else if (choice == 2) displayBooks(books, n);
        else if (choice == 3) addBookAtPosition(books, &n);
        else if (choice == 4) deleteBookByID(books, &n);
        else if (choice == 5) updateBook(books, n);
        else if (choice == 6) sortBooks(books, n);
        else if (choice == 7) searchByTitle(books, n);
        else if (choice == 8) break;
        else printf("Lua chon khong hop le\n");
    }

    return 0;
}