#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BORROWS 100
#define PAGE_SIZE 10

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    int bookId;
    char title[50];
    char author[50];
    int publishYear;
    int quantity;
} Book;

typedef struct {
    int borrowId; //Ma phieu muon
    int bookId;
    Date borrowDate; //Thoi gian muon sach
    Date returnDate; //Thoi gian tra sach
    char borrowerName[50];
    int status; // 0: da tra, 1: dang muon, default la  1
} Borrow;

//Mang luu sach va phieu muon
Book books[MAX_BOOKS];
Borrow borrows[MAX_BORROWS];
int bookCount = 0;
int borrowCount = 0;
int nextBookId = 1;
int nextBorrowId = 1;

// Ham nhap so nguyen
int inputInt(char *message) {
    int value;
    printf("%s", message);
    while (scanf("%d", &value) != 1) {
        printf("Phai nhap so nguyen!\n");
        printf("%s", message);
        while (getchar() != '\n');
    }
    getchar();
    return value;
}

// Ham kiem tra chuoi rong
int isEmptyString(char *str) {
    if (strlen(str) == 0) return 1;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] != ' ' && str[i] != '\t') return 0;
    }
    return 1;
}

// Ham nhap chuoi khong rong
void inputString(char *str, int size, char *fieldName) {
    printf("Moi ban nhap %s: ", fieldName);
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = 0;

    while (isEmptyString(str)) {
        printf("%s khong duoc de trong!\n", fieldName);
        printf("Vui long nhap lai %s: ", fieldName);
        fgets(str, size, stdin);
        str[strcspn(str, "\n")] = 0;
    }
}

// Ham tim sach theo bookId
int findBookByBookId(int bookId) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].bookId == bookId)
            return i;
    }
    return -1;
}

// Ham tim sach theo borrowId
int findBorrowByBorrowId(int borrowId) {
    for (int i = 0; i < borrowCount; i++) {
        if (borrows[i].borrowId == borrowId) return i;
    }
    return -1;
}

// Ham kiem tra xem sach co dang muon khong
int isBookBorrowed(int bookId) {
    for (int i = 0; i < borrowCount; i++) {
        if (borrows[i].bookId == bookId && borrows[i].status == 1)
            return 1;
    }
    return 0;
}

// Ham nhap date
Date inputDate(char *fieldName) {
    Date date;
    printf("Moi ban nhap %s:\n", fieldName);

    date.day = inputInt("  Ngay: ");
    while (date.day < 1 || date.day > 31) {
        printf(" Ngay nhap phai tu 1 den 31!\n");
        date.day = inputInt("  Vui long nhap lai ngay: ");
    }

    date.month = inputInt("  Thang: ");
    while (date.month < 1 || date.month > 12) {
        printf("Thang phai tu 1 den 12!\n");
        date.month = inputInt("  Vui long nhap lai thang: ");
    }

    date.year = inputInt("  Nam: ");
    while (date.year <= 1900 || date.year > 2025) {
        printf("Nam phai >= 1900 va it hon hoac bang 2025!\n");
        date.year = inputInt("  Vui long nhap lai nam: ");
    }

    return date;
}

// Ham chuyen chu hoa sang chu thuong
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + 32;
        }
    }
}

//F01: Ham them sach
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("\nKho sach da day!\n");
        return;
    }
    Book newBook;

    newBook.bookId = nextBookId++;
    printf("Ma sach : %d\n", newBook.bookId);

    inputString(newBook.title, 50, "tieu de");
    inputString(newBook.author, 50, "tac gia");

    newBook.publishYear = inputInt("Nhap nam xuat ban: ");
    while (newBook.publishYear <= 1900 || newBook.publishYear > 2025) {
        printf("Nam phai lon hon 1900 va it hon hoac bang 2025!\n");
        newBook.publishYear = inputInt("Vui long nhap lai nam: ");
    }

    newBook.quantity = inputInt("Nhap so luong: ");
    while (newBook.quantity < 0) {
        printf("So luong phai >= 0!\n");
        newBook.quantity = inputInt("Vui long nhap lai so luong: ");
    }

    books[bookCount++] = newBook;
    printf("\n=> Them sach thanh cong!\n");
}

// F02: Ham cap nhat sach
void updateBook() {
    if (bookCount == 0) {
        printf("\nChua co sach nao!\n");
        return;
    }
    int bookId = inputInt("Nhap bookId can cap nhat: ");

    int index = findBookByBookId(bookId);
    if (index == -1) {
        printf("\nKhong tim thay sach co bookId = %d!\n", bookId);
        return;
    }

    printf("\nThong tin sach:\n");
    printf("ID: %d | TIEU DE: %s | TAC GIA: %s | NAM XUAT BAN: %d | SO LUONG: %d\n",
           books[index].bookId, books[index].title, books[index].author,
           books[index].publishYear, books[index].quantity);

    printf("\nCap nhat title moi:\n");
    inputString(books[index].title, 50, "title");

    printf("\nCap nhat author moi:\n");
    inputString(books[index].author, 50, "author");

    books[index].publishYear = inputInt("Nhap nam xuat ban moi: ");
    while (books[index].publishYear <= 1900 || books[index].publishYear > 2025) {
        printf("Nam xuat ban phai lon hon 1900 va be hon hoac bang 2025!\n");
        books[index].publishYear = inputInt("Nhap lai: ");
    }

    books[index].quantity = inputInt("Nhap so luong moi: ");
    while (books[index].quantity < 0) {
        printf("So luong phai >= 0!\n");
        books[index].quantity = inputInt("Nhap lai: ");
    }

    printf("\n=> Cap nhat thanh cong!\n");
}

// F03: Ham hien thi sach (co phan trang)
void displayBooks() {
    if (bookCount == 0) {
        printf("\nChua co sach nao!\n");
        return;
    }
    int currentPage = 1;
    int totalPages = (bookCount + PAGE_SIZE - 1) / PAGE_SIZE;

    while (1) {
        int start = (currentPage - 1) * PAGE_SIZE;
        int end = (start + PAGE_SIZE > bookCount) ? bookCount : start + PAGE_SIZE;
        printf("\n=====DANH SACH SACH (TRANG %d/%d)=====\n", currentPage, totalPages);
        printf("------------------------------------------------------------------------\n");
        printf("%-8s %-22s %-18s %-12s %-8s\n", "ID", "TIEU DE", "TAC GIA", "NAM", "SO LUONG");
        printf("------------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("%-8d %-22s %-18s %-12d %-8d\n",
                   books[i].bookId, books[i].title, books[i].author,
                   books[i].publishYear, books[i].quantity);
        }
        printf("------------------------------------------------------------------------\n");
        if (currentPage > 1) printf("1. Trang truoc\n");
        printf("2. Thoat\n");
        if (currentPage < totalPages) printf("3. Trang tiep\n");

        int choicePage = inputInt("Chon: ");

        if (choicePage == 1 && currentPage > 1) {
            currentPage--;
        } else if (choicePage == 2) {
            break;
        } else if (choicePage == 3 && currentPage < totalPages) {
            currentPage++;
        } else {
            printf("\nLua chon khong hop le!\n");
        }
    }
}

// F04: Xoa thong tin sach
void deleteBook() {
    if (bookCount == 0) {
        printf("\nChua co sach nao!\n");
        return;
    }
    printf("\n===== XOA THONG TIN SACH =====\n");
    int bookId = inputInt("Nhap bookId can xoa: ");

    int index = findBookByBookId(bookId);
    if (index == -1) {
        printf("\nKhong tim thay sach co bookId = %d!\n", bookId);
        return;
    }
    if (isBookBorrowed(bookId)) {
        printf("\nSach dang duoc muon, khong the xoa !\n");
        return;
    }
    printf("\nSach se bi xoa: %s (ID: %d)\n", books[index].title, books[index].bookId);

    for (int i = index; i < bookCount - 1; i++) {
        books[i] = books[i + 1];
    }
    bookCount--;

    printf("\n=> Xoa sach thanh cong!\n");
}

// F05: Tim kiem sach
void searchBook() {
    if (bookCount == 0) {
        printf("\nChua co sach nao!\n");
        return;
    }

    char searchName[50];
    printf("\n====TIM KIEM SACH=====\n");
    inputString(searchName, 50, "ten sach can tim");

    // Chuyen chuoi tim kiem sang chu thuong
    char lowerSearchName[50];
    strcpy(lowerSearchName, searchName);
    toLowerCase(lowerSearchName);

    printf("\n===== KET QUA TIM KIEM =====\n");
    printf("%-8s %-22s %-18s %-12s %-8s\n", "ID", "TIEU DE", "TAC GIA", "NAM", "SO LUONG");
    printf("------------------------------------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < bookCount; i++) {
        // Chuyen title sang chu thuong de so sanh
        char lowerTitle[50];
        strcpy(lowerTitle, books[i].title);
        toLowerCase(lowerTitle);

        // Tim kiem tuong doi (chua chuoi con)
        if (strstr(lowerTitle, lowerSearchName) != NULL) {
            printf("%-8d %-22s %-18s %-12d %-8d\n",
                   books[i].bookId, books[i].title, books[i].author,
                   books[i].publishYear, books[i].quantity);
            found++;
        }
        printf("------------------------------------------------------------------------\n");
    }

    if (found == 0) {
        printf("Khong tim thay sach!\n");
    } else {
        printf("Tim thay %d sach\n", found);
    }
}

// F06: Them moi phieu muon
void addBorrow() {
    if (borrowCount >= MAX_BORROWS) {
        printf("\nDanh sach phieu muon da day!\n");
        return;
    }
    Borrow newBorrow;
    printf("\n===== THEM PHIEU MUON MOI =====\n");

    // BorrowId tu dong
    newBorrow.borrowId = nextBorrowId++;
    printf("Ma phieu muon: %d\n", newBorrow.borrowId);

    // Nhap bookId
    newBorrow.bookId = inputInt("Nhap ma sach muon (bookId): ");
    while (findBookByBookId(newBorrow.bookId) == -1) {
        printf("Khong ton tai sach co bookId la %d!\n", newBorrow.bookId);
        newBorrow.bookId = inputInt("Nhap lai bookId: ");
    }

    // Nhap borrowDate
    newBorrow.borrowDate = inputDate("ngay muon (borrowDate)");

    // Nhap returnDate
    newBorrow.returnDate = inputDate("ngay tra (returnDate)");

    // Nhap borrowerName
    inputString(newBorrow.borrowerName, 50, "ten nguoi muon (borrowerName)");

    // Nhap status;
    newBorrow.status = inputInt("Nhap trang thai (status - 0: da tra, 1: dang muon): ");
    while (newBorrow.status != 0 && newBorrow.status != 1) {
        printf("Status chi co gia tri 0 hoac 1!\n");
        newBorrow.status = inputInt("Nhap lai status: ");
    }
    // Luu phieu muon
    borrows[borrowCount++] = newBorrow;
    printf("\n=> Them phieu muon thanh cong!\n");
    printf("borrowId: %d\n", newBorrow.borrowId);
    printf("bookId: %d\n", newBorrow.bookId);
    printf("borrowDate: %d/%d/%d\n", newBorrow.borrowDate.day, newBorrow.borrowDate.month, newBorrow.borrowDate.year);
    printf("returnDate: %d/%d/%d\n", newBorrow.returnDate.day, newBorrow.returnDate.month, newBorrow.returnDate.year);
    printf("borrowerName: %s\n", newBorrow.borrowerName);
    printf("status: %d (%s)\n", newBorrow.status, newBorrow.status == 1 ? "dang muon" : "da tra");
}

// F07: Tra sach
void returnBook() {
    if (borrowCount == 0) {
        printf("\nChua co phieu muon nao!\n");
        return;
    }

    printf("\n===== TRA SACH =====\n");
    int borrowId = inputInt("Nhap ma phieu muon (borrowId): ");

    int index = findBorrowByBorrowId(borrowId);
    if (index == -1) {
        printf("\nKhong tim thay phieu muon!\n");
        return;
    }

    // Hien thi thong tin phieu muon hien tai
    printf("\nThong tin phieu muon:\n");
    printf("borrowId: %d\n", borrows[index].borrowId);
    printf("bookId: %d\n", borrows[index].bookId);
    printf("borrowDate: %d/%d/%d\n", borrows[index].borrowDate.day,
           borrows[index].borrowDate.month, borrows[index].borrowDate.year);
    printf("borrowerName: %s\n", borrows[index].borrowerName);
    printf("status: %s\n", borrows[index].status == 1 ? "dang muon" : "da tra");

    // Kiem tra da tra chua
    if (borrows[index].status == 0) {
        printf("\nSach nay da duoc tra roi!\n");
        return;
    }
    // Nhap ngay tra
    printf("\n");
    borrows[index].returnDate = inputDate("ngay tra sach (returnDate)");

    // Cap nhat trang thai
    borrows[index].status = 0;

    printf("\n=> Tra sach thanh cong!\n");
    printf("returnDate: %d/%d/%d\n", borrows[index].returnDate.day,
           borrows[index].returnDate.month, borrows[index].returnDate.year);
    printf("status: da tra\n");
}

// F08: Hien thi danh sach phieu muon (co phan trang)
void displayBorrows() {
    if (borrowCount == 0) {
        printf("\nDanh sach phieu muon trong!\n");
        return;
    }

    int currentPage = 1;
    int totalPages = (borrowCount + PAGE_SIZE - 1) / PAGE_SIZE;

    while (1) {
        int start = (currentPage - 1) * PAGE_SIZE;
        int end = (start + PAGE_SIZE > borrowCount) ? borrowCount : start + PAGE_SIZE;

        printf("\n===== DANH SACH PHIEU MUON (Trang %d/%d) =====\n", currentPage, totalPages);
        printf("%-10s %-8s %-12s %-12s %-20s %-12s\n","ID MUON", "ID SACH", "NGAY MUON", "NGAY TRA", "NGUOI MUON", "STATUS");
        printf("--------------------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            printf("%-10d %-8d %02d/%02d/%04d   %02d/%02d/%04d   %-20s %-12s\n",
                   borrows[i].borrowId,
                   borrows[i].bookId,
                   borrows[i].borrowDate.day, borrows[i].borrowDate.month, borrows[i].borrowDate.year,
                   borrows[i].returnDate.day, borrows[i].returnDate.month, borrows[i].returnDate.year,
                   borrows[i].borrowerName,
                   borrows[i].status == 1 ? "DANG MUON" : "DA TRA");
        }

        printf("--------------------------------------------------------------------------------\n");
        if (currentPage > 1) printf("1. Trang truoc\n");
        printf("2. Thoat\n");
        if (currentPage < totalPages) printf("3. Trang tiep\n");

        int choicePage = inputInt("Chon (choicePage): ");

        if (choicePage == 1 && currentPage > 1) {
            currentPage--;
        } else if (choicePage == 2) {
            break;
        } else if (choicePage == 3 && currentPage < totalPages) {
            currentPage++;
        } else {
            printf("\nLua chon khong hop le!\n");
        }
    }
}

int main() {
    int mainChoice, bookChoice;
    //MENU CHINH
    while (1) {
        printf("|====================================MENU====================================|\n");
        printf("|                            1. QUAN LY SACH                                 |\n");
        printf("|                            2. QUAN LY PHIEU MUON                           |\n");
        printf("|                            3. THOAT                                        |\n");
        printf("|============================================================================|\n");
        mainChoice = inputInt("Chon chuc nang: ");

        //MENU SACH
        switch (mainChoice) {
            case 1:
                while (1) {

                    printf("||=======================QUAN LY SACH=========================||\n");
                    printf("||                   1. THEM SACH MOI                         ||\n");
                    printf("||                   2. CAP NHAT THONG TIN SACH               ||\n");
                    printf("||                   3. HIEN THI DANH SACH                    ||\n");
                    printf("||                   4. XOA THONG TIN SACH                    ||\n");
                    printf("||                   5. TIM KIEM SACH                         ||\n");
                    printf("||                   6. THOAT                                 ||\n");
                    printf("||============================================================||\n");
                    bookChoice = inputInt("Chon chuc nang: ");

                    switch (bookChoice) {
                        case 1:
                            addBook();
                            break;
                        case 2:
                            updateBook();
                            break;
                        case 3:
                            displayBooks();
                            break;
                        case 4:
                            deleteBook();
                            break;
                        case 5:
                            searchBook();
                            break;
                        case 6:
                            break;
                        default:
                            printf("\nVui long chon tu 1 - 6!\n");
                    }

                    if (bookChoice == 6)
                        break;
                }
                break;

            case 2: // Quan li phieu muon
                while (1) {
                    printf("||====================QUAN LY PHIEU MUON==================||\n");
                    printf("||                 1. THEM PHIEU MUON MOI                 ||\n");
                    printf("||                 2. HIEN THI DANH SACH PHIEU MUON       ||\n");
                    printf("||                 3. TRA SACH                            ||\n");
                    printf("||                 4. QUAY LAI                            ||\n");
                    printf("||========================================================||\n");
                    int borrowChoice = inputInt("Chon chuc nang: ");

                switch (borrowChoice) {
                case 1:
                    addBorrow();
                    break;
                case 2:
                    displayBorrows();
                    break;
                case 3:
                    returnBook();
                    break;
                case 4:
                    printf("\nQuay lai menu chinh\n");
                    break;
                default:
                    printf("\nLua chon khong hop le!\n");
                }

                if (borrowChoice == 4) break;
            }
                break;

            case 3:
                printf("\nTam biet!\n");
                return 0;

            default:
                printf("\nLua chon khong hop le!\n");
        }
    }

    return 0;
}
