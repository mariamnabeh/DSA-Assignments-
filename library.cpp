#include <iostream>
#include <string>
using namespace std;

class Person {
private:
    int id;
    string name, email;
public:
    Person(int i = 0, string n = "", string e = "") { id = i; name = n; email = e; }
    virtual ~Person() {}
    int getId() { return id; }
    string getName() { return name; }
    string getEmail() { return email; }
    void setId(int i) { id = i; }
    void setName(string n) { name = n; }
    void setEmail(string e) { email = e; }
    virtual void displayInfo() {
        cout << "ID: " << id << " | Name: " << name << " | Email: " << email;
    }
};

class Student : public Person {
private:
    string department;
    int level;
public:
    Student(int i = 0, string n = "", string e = "", string d = "", int l = 1) : Person(i, n, e) {
        department = d;
        level = l;
    }
    string getDepartment() { return department; }
    int getLevel() { return level; }
    void setDepartment(string d) { department = d; }
    void setLevel(int l) { level = l; }
    virtual void displayInfo() {
        Person::displayInfo();
        cout << " | Dept: " << department << " | Level: " << level << endl;
    }
};

class Librarian : public Person {
private:
    int employeeId;
    double salary;
public:
    Librarian(int i = 0, string n = "", string e = "", int emp = 0, double s = 0) : Person(i, n, e) {
        employeeId = emp;
        salary = s;
    }
    int getEmployeeId() { return employeeId; }
    double getSalary() { return salary; }
    void setEmployeeId(int emp) { employeeId = emp; }
    void setSalary(double s) { salary = s; }
    virtual void displayInfo() {
        Person::displayInfo();
        cout << " | Employee ID: " << employeeId << " | Salary: " << salary << endl;
    }
};

struct QueueNode {
    Student student;
    QueueNode *next;
};

class Queue {
private:
    QueueNode *frontPtr, *rearPtr;
public:
    Queue() { frontPtr = rearPtr = NULL; }
    ~Queue() {
        Student s;
        while (dequeue(s));
    }
    bool isEmpty() { return frontPtr == NULL; }
    void enqueue(Student s) {
        QueueNode *n = new QueueNode;
        n->student = s;
        n->next = NULL;
        if (isEmpty())
            frontPtr = rearPtr = n;
        else {
            rearPtr->next = n;
            rearPtr = n;
        }
    }
    bool dequeue(Student &s) {
        if (isEmpty())
            return false;
        QueueNode *temp = frontPtr;
        s = temp->student;
        frontPtr = frontPtr->next;
        if (frontPtr == NULL)
            rearPtr = NULL;
        delete temp;
        return true;
    }
    void front() {
        if (isEmpty())
            cout << "Queue is empty." << endl;
        else
            frontPtr->student.displayInfo();
    }
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        for (QueueNode *p = frontPtr; p != NULL; p = p->next)
            p->student.displayInfo();
    }
};

class Book {
private:
    string isbn, title, author;
    bool available;
    Queue reservations;
public:
    Book(string i = "", string t = "", string a = "") {
        isbn = i;
        title = t;
        author = a;
        available = true;
    }
    virtual ~Book() {}
    string getIsbn() { return isbn; }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    void setTitle(string t) { title = t; }
    void setAuthor(string a) { author = a; }
    bool isAvailable() { return available; }
    void setAvailable(bool a) { available = a; }
    Queue &getReservations() { return reservations; }
    virtual void displayInfo() {
        cout << "ISBN: " << isbn << " | Title: " << title << " | Author: " << author;
        if (available)
            cout << " | Available";
        else
            cout << " | Borrowed";
    }
};

class FictionBook : public Book {
private:
    string genre;
public:
    FictionBook(string i = "", string t = "", string a = "", string g = "") : Book(i, t, a) { genre = g; }
    string getGenre() { return genre; }
    void setGenre(string g) { genre = g; }
    virtual void displayInfo() {
        cout << "[Fiction] ";
        Book::displayInfo();
        cout << " | Genre: " << genre << endl;
    }
};

class NonFictionBook : public Book {
private:
    string subject;
public:
    NonFictionBook(string i = "", string t = "", string a = "", string s = "") : Book(i, t, a) { subject = s; }
    string getSubject() { return subject; }
    void setSubject(string s) { subject = s; }
    virtual void displayInfo() {
        cout << "[Non-Fiction] ";
        Book::displayInfo();
        cout << " | Subject: " << subject << endl;
    }
};

struct FictionNode {
    FictionBook *book;
    FictionNode *next;
};

class FictionList {
private:
    FictionNode *head;
public:
    FictionList() { head = NULL; }
    ~FictionList() {
        while (head != NULL) {
            FictionNode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
        }
    }
    void addBook(FictionBook *b) {
        FictionNode *n = new FictionNode;
        n->book = b;
        n->next = NULL;
        if (head == NULL) {
            head = n;
            return;
        }
        FictionNode *p = head;
        while (p->next != NULL)
            p = p->next;
        p->next = n;
    }
    bool deleteBook(string isbn) {
        if (head == NULL)
            return false;
        if (head->book->getIsbn() == isbn) {
            FictionNode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
            return true;
        }
        FictionNode *p = head;
        while (p->next != NULL && p->next->book->getIsbn() != isbn)
            p = p->next;
        if (p->next == NULL)
            return false;
        FictionNode *temp = p->next;
        p->next = temp->next;
        delete temp->book;
        delete temp;
        return true;
    }
    FictionBook *searchBook(string isbn) {
        for (FictionNode *p = head; p != NULL; p = p->next)
            if (p->book->getIsbn() == isbn)
                return p->book;
        return NULL;
    }
    void displayBooks() {
        if (head == NULL) {
            cout << "No fiction books." << endl;
            return;
        }
        for (FictionNode *p = head; p != NULL; p = p->next)
            p->book->displayInfo();
        cout << "Total: " << countBooks() << endl;
    }
    int countBooks() {
        int count = 0;
        for (FictionNode *p = head; p != NULL; p = p->next)
            count++;
        return count;
    }
};

struct NonFictionNode {
    NonFictionBook *book;
    NonFictionNode *next, *prev;
};

class NonFictionList {
private:
    NonFictionNode *head, *tail;
public:
    NonFictionList() { head = tail = NULL; }
    ~NonFictionList() {
        while (head != NULL) {
            NonFictionNode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
        }
    }
    void addBook(NonFictionBook *b) {
        NonFictionNode *n = new NonFictionNode;
        n->book = b;
        n->next = NULL;
        n->prev = tail;
        if (head == NULL)
            head = n;
        else
            tail->next = n;
        tail = n;
    }
    NonFictionBook *searchBook(string isbn) {
        for (NonFictionNode *p = head; p != NULL; p = p->next)
            if (p->book->getIsbn() == isbn)
                return p->book;
        return NULL;
    }
    bool deleteBook(string isbn) {
        NonFictionNode *p = head;
        while (p != NULL && p->book->getIsbn() != isbn)
            p = p->next;
        if (p == NULL)
            return false;
        if (p->prev != NULL)
            p->prev->next = p->next;
        else
            head = p->next;
        if (p->next != NULL)
            p->next->prev = p->prev;
        else
            tail = p->prev;
        delete p->book;
        delete p;
        return true;
    }
    void displayForward() {
        if (head == NULL) {
            cout << "No non-fiction books." << endl;
            return;
        }
        for (NonFictionNode *p = head; p != NULL; p = p->next)
            p->book->displayInfo();
    }
    void displayBackward() {
        if (tail == NULL) {
            cout << "No non-fiction books." << endl;
            return;
        }
        for (NonFictionNode *p = tail; p != NULL; p = p->prev)
            p->book->displayInfo();
    }
};

struct StackNode {
    string isbn, title;
    StackNode *next;
};

class Stack {
private:
    StackNode *top;
public:
    Stack() { top = NULL; }
    ~Stack() {
        while (top != NULL)
            pop();
    }
    bool isEmpty() { return top == NULL; }
    void push(string isbn, string title) {
        StackNode *n = new StackNode;
        n->isbn = isbn;
        n->title = title;
        n->next = top;
        top = n;
    }
    void pop() {
        if (isEmpty())
            return;
        StackNode *temp = top;
        top = top->next;
        delete temp;
    }
    void peek() {
        if (isEmpty())
            cout << "No returned books yet." << endl;
        else
            cout << "Last returned: " << top->title << " (" << top->isbn << ")" << endl;
    }
    void displayAll() {
        for (StackNode *p = top; p != NULL; p = p->next)
            cout << p->title << " (" << p->isbn << ")" << endl;
    }
};

FictionList fiction;
NonFictionList nonFiction;
Stack returned;

Book *findBook(string isbn) {
    Book *b = fiction.searchBook(isbn);
    if (b == NULL)
        b = nonFiction.searchBook(isbn);
    return b;
}

Book *askBook() {
    string isbn;
    cout << "ISBN: ";
    cin >> isbn;
    Book *b = findBook(isbn);
    if (b == NULL)
        cout << "Book not found." << endl;
    return b;
}

void reserve(Book *b) {
    int id, level;
    string name, email, dept;
    cout << "Student ID: ";
    cin >> id;
    cout << "Name: ";
    cin >> name;
    cout << "Email: ";
    cin >> email;
    cout << "Department: ";
    cin >> dept;
    cout << "Level: ";
    cin >> level;
    b->getReservations().enqueue(Student(id, name, email, dept, level));
    cout << "Reservation added." << endl;
}

int main() {
    Person *p1 = new Librarian(1, "Mona", "mona@mail.com", 501, 6000);
    Person *p2 = new Student(2, "Sara", "sara@mail.com", "CS", 2);
    p1->displayInfo();
    p2->displayInfo();
    delete p1;
    delete p2;

    int choice = 0;
    while (choice != 14) {
        cout << "\n1. Add a Fiction Book\n2. Add a Non-Fiction Book\n3. Delete a Book\n4. Search for a Book\n"
             << "5. Display All Fiction Books\n6. Display Non-Fiction Books (Forward)\n"
             << "7. Display Non-Fiction Books (Backward)\n8. Borrow a Book\n9. Return a Book\n"
             << "10. Display Recently Returned Books (Stack)\n11. Add a Book Reservation (Queue)\n"
             << "12. Serve Next Reservation\n13. Display Reservation Queue\n14. Exit\n"
             << "Choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        if (choice == 1 || choice == 2) {
            string isbn, title, author, extra;
            cout << "ISBN: ";
            cin >> isbn;
            if (findBook(isbn) != NULL) {
                cout << "This ISBN already exists." << endl;
                continue;
            }
            cout << "Title: ";
            cin >> title;
            cout << "Author: ";
            cin >> author;
            if (choice == 1) {
                cout << "Genre: ";
                cin >> extra;
                fiction.addBook(new FictionBook(isbn, title, author, extra));
            } else {
                cout << "Subject: ";
                cin >> extra;
                nonFiction.addBook(new NonFictionBook(isbn, title, author, extra));
            }
            cout << "Book added." << endl;
        }
        else if (choice == 3) {
            string isbn;
            cout << "ISBN: ";
            cin >> isbn;
            if (fiction.deleteBook(isbn) || nonFiction.deleteBook(isbn))
                cout << "Book deleted." << endl;
            else
                cout << "Book not found." << endl;
        }
        else if (choice == 4) {
            Book *b = askBook();
            if (b != NULL)
                b->displayInfo();
        }
        else if (choice == 5)
            fiction.displayBooks();
        else if (choice == 6)
            nonFiction.displayForward();
        else if (choice == 7)
            nonFiction.displayBackward();
        else if (choice == 8) {
            Book *b = askBook();
            if (b == NULL)
                continue;
            if (b->isAvailable()) {
                b->setAvailable(false);
                cout << "Book borrowed." << endl;
            } else {
                char answer;
                cout << "Book is borrowed. Reserve it? (y/n): ";
                cin >> answer;
                if (answer == 'y' || answer == 'Y')
                    reserve(b);
            }
        }
        else if (choice == 9) {
            Book *b = askBook();
            if (b == NULL)
                continue;
            if (b->isAvailable()) {
                cout << "This book is not borrowed." << endl;
                continue;
            }
            b->setAvailable(true);
            returned.push(b->getIsbn(), b->getTitle());
            cout << "Book returned." << endl;
            Student next;
            if (b->getReservations().dequeue(next)) {
                b->setAvailable(false);
                cout << "Book given to: ";
                next.displayInfo();
            }
        }
        else if (choice == 10) {
            returned.peek();
            returned.displayAll();
        }
        else if (choice == 11) {
            Book *b = askBook();
            if (b != NULL)
                reserve(b);
        }
        else if (choice == 12) {
            Book *b = askBook();
            if (b == NULL)
                continue;
            Student next;
            if (b->getReservations().isEmpty())
                cout << "No reservations." << endl;
            else if (!b->isAvailable())
                cout << "Book is still borrowed." << endl;
            else {
                b->getReservations().dequeue(next);
                b->setAvailable(false);
                cout << "Book given to: ";
                next.displayInfo();
            }
        }
        else if (choice == 13) {
            Book *b = askBook();
            if (b != NULL)
                b->getReservations().display();
        }
        else if (choice != 14)
            cout << "Invalid choice." << endl;
    }
    cout << "Goodbye." << endl;
    return 0;
}