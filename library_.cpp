#include <iostream>
#include <string>
using namespace std;

class Person {
private:
    int id;
    string name, email;
public:
    Person(int i = 0, string n = "", string e = "") { id = i; name = n; email = e; }
    int getid() { return id; }
    string getname() { return name; }
    string getemail() { return email; }
    void setid(int i) { id = i; }
    void setname(string n) { name = n; }
    void setemail(string e) { email = e; }
    void show() {
        cout << "ID: " << id << endl;
        cout << "Name: " << name << endl;
        cout << "Email: " << email << endl;
    }
};

class Student : public Person {
private:
    string dept;
    int level;
public:
    Student(int i = 0, string n = "", string e = "", string d = "", int l = 1) : Person(i, n, e) {
        dept = d;
        level = l;
    }
    string getdept() { return dept; }
    int getlevel() { return level; }
    void setdept(string d) { dept = d; }
    void setlevel(int l) { level = l; }
    void show() {
        Person::show();
        cout << "Department: " << dept << endl;
        cout << "Level: " << level << endl << endl;
    }
};

class Librarian : public Person {
private:
    int empid;
    double salary;
public:
    Librarian(int i = 0, string n = "", string e = "", int emp = 0, double s = 0) : Person(i, n, e) {
        empid = emp;
        salary = s;
    }
    int getempid() { return empid; }
    double getsalary() { return salary; }
    void setempid(int emp) { empid = emp; }
    void setsalary(double s) { salary = s; }
    void show() {
        Person::show();
        cout << "Employee ID: " << empid << endl;
        cout << "Salary: " << salary << endl << endl;
    }
};

struct Qnode {
    Student student;
    Qnode *next;
};

class Queue {
private:
    Qnode *head, *tail;
public:
    Queue() { head = tail = NULL; }
    ~Queue() {
        while (!empty())
            dequeue();
    }
    bool empty() { return head == NULL; }
    void enqueue(Student s) {
        Qnode *n = new Qnode;
        n->student = s;
        n->next = NULL;
        if (empty())
            head = tail = n;
        else {
            tail->next = n;
            tail = n;
        }
    }
    Student dequeue() {
        if (empty())
            return Student();
        Qnode *temp = head;
        Student s = temp->student;
        head = head->next;
        if (head == NULL)
            tail = NULL;
        delete temp;
        return s;
    }
    void front() {
        if (empty())
            cout << "Queue is empty." << endl;
        else
            head->student.show();
    }
    void show() {
        if (empty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        for (Qnode *p = head; p != NULL; p = p->next)
            p->student.show();
    }
};

class Book {
private:
    string isbn, title, author;
    bool available;
    Queue waiting;
public:
    Book(string i = "", string t = "", string a = "") {
        isbn = i;
        title = t;
        author = a;
        available = true;
    }
    virtual ~Book() {}
    string getisbn() { return isbn; }
    string gettitle() { return title; }
    string getauthor() { return author; }
    void settitle(string t) { title = t; }
    void setauthor(string a) { author = a; }
    bool isavail() { return available; }
    void setavail(bool a) { available = a; }
    Queue *getqueue() { return &waiting; }
    virtual void show() {
        cout << "ISBN: " << isbn << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        if (available)
            cout << "Status: Available" << endl;
        else
            cout << "Status: Borrowed" << endl;
    }
};

class Fiction : public Book {
private:
    string genre;
public:
    Fiction(string i = "", string t = "", string a = "", string g = "") : Book(i, t, a) { genre = g; }
    string getgenre() { return genre; }
    void setgenre(string g) { genre = g; }
    void show() {
        Book::show();
        cout << "Genre: " << genre << endl << endl;
    }
};

class Nonfic : public Book {
private:
    string subject;
public:
    Nonfic(string i = "", string t = "", string a = "", string s = "") : Book(i, t, a) { subject = s; }
    string getsubject() { return subject; }
    void setsubject(string s) { subject = s; }
    void show() {
        Book::show();
        cout << "Subject: " << subject << endl << endl;
    }
};

struct Fnode {
    Fiction *book;
    Fnode *next;
};

class Flist {
private:
    Fnode *head;
public:
    Flist() { head = NULL; }
    ~Flist() {
        while (head != NULL) {
            Fnode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
        }
    }
    void add(Fiction *b) {
        Fnode *n = new Fnode;
        n->book = b;
        n->next = NULL;
        if (head == NULL) {
            head = n;
            return;
        }
        Fnode *p = head;
        while (p->next != NULL)
            p = p->next;
        p->next = n;
    }
    bool del(string isbn) {
        if (head == NULL)
            return false;
        if (head->book->getisbn() == isbn) {
            Fnode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
            return true;
        }
        Fnode *p = head;
        while (p->next != NULL && p->next->book->getisbn() != isbn)
            p = p->next;
        if (p->next == NULL)
            return false;
        Fnode *temp = p->next;
        p->next = temp->next;
        delete temp->book;
        delete temp;
        return true;
    }
    Fiction *search(string isbn) {
        for (Fnode *p = head; p != NULL; p = p->next)
            if (p->book->getisbn() == isbn)
                return p->book;
        return NULL;
    }
    void show() {
        if (head == NULL) {
            cout << "No fiction books." << endl;
            return;
        }
        for (Fnode *p = head; p != NULL; p = p->next)
            p->book->show();
        cout << "Total: " << count() << endl;
    }
    int count() {
        int n = 0;
        for (Fnode *p = head; p != NULL; p = p->next)
            n++;
        return n;
    }
};

struct Nnode {
    Nonfic *book;
    Nnode *next, *prev;
};

class Nlist {
private:
    Nnode *head, *tail;
public:
    Nlist() { head = tail = NULL; }
    ~Nlist() {
        while (head != NULL) {
            Nnode *temp = head;
            head = head->next;
            delete temp->book;
            delete temp;
        }
    }
    void add(Nonfic *b) {
        Nnode *n = new Nnode;
        n->book = b;
        n->next = NULL;
        n->prev = tail;
        if (head == NULL)
            head = n;
        else
            tail->next = n;
        tail = n;
    }
    Nonfic *search(string isbn) {
        for (Nnode *p = head; p != NULL; p = p->next)
            if (p->book->getisbn() == isbn)
                return p->book;
        return NULL;
    }
    bool del(string isbn) {
        Nnode *p = head;
        while (p != NULL && p->book->getisbn() != isbn)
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
    void forward() {
        if (head == NULL) {
            cout << "No non-fiction books." << endl;
            return;
        }
        for (Nnode *p = head; p != NULL; p = p->next)
            p->book->show();
    }
    void backward() {
        if (tail == NULL) {
            cout << "No non-fiction books." << endl;
            return;
        }
        for (Nnode *p = tail; p != NULL; p = p->prev)
            p->book->show();
    }
};

struct Snode {
    string isbn, title;
    Snode *next;
};

class Stack {
private:
    Snode *top;
public:
    Stack() { top = NULL; }
    ~Stack() {
        while (top != NULL)
            pop();
    }
    bool empty() { return top == NULL; }
    void push(string isbn, string title) {
        Snode *n = new Snode;
        n->isbn = isbn;
        n->title = title;
        n->next = top;
        top = n;
    }
    void pop() {
        if (empty())
            return;
        Snode *temp = top;
        top = top->next;
        delete temp;
    }
    void peek() {
        if (empty())
            cout << "No returned books yet." << endl;
        else
            cout << "Last returned: " << top->title << " (" << top->isbn << ")" << endl;
    }
    void show() {
        for (Snode *p = top; p != NULL; p = p->next)
            cout << p->title << " (" << p->isbn << ")" << endl;
    }
};

Flist fiction;
Nlist nonfiction;
Stack returned;

Book *find(string isbn) {
    Book *b = fiction.search(isbn);
    if (b == NULL)
        b = nonfiction.search(isbn);
    return b;
}

Book *ask() {
    string isbn;
    cout << "ISBN: ";
    cin >> isbn;
    Book *b = find(isbn);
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
    b->getqueue()->enqueue(Student(id, name, email, dept, level));
    cout << "Reservation added." << endl;
}

int main() {

    int choice = 0;
    while (choice != 14) {
        cout << endl;
        cout << "1. Add Fiction" << endl;
        cout << "2. Add Non-Fiction" << endl;
        cout << "3. Delete Book" << endl;
        cout << "4. Search Book" << endl;
        cout << "5. Show Fiction" << endl;
        cout << "6. Show Non-Fiction (Forward)" << endl;
        cout << "7. Show Non-Fiction (Backward)" << endl;
        cout << "8. Borrow Book" << endl;
        cout << "9. Return Book" << endl;
        cout << "10. Returned Books (Stack)" << endl;
        cout << "11. Reserve Book" << endl;
        cout << "12. Serve Reservation" << endl;
        cout << "13. Show Queue" << endl;
        cout << "14. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            string isbn, title, author, extra;
            cout << "ISBN: ";
            cin >> isbn;
            if (find(isbn) != NULL) {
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
                fiction.add(new Fiction(isbn, title, author, extra));
            } else {
                cout << "Subject: ";
                cin >> extra;
                nonfiction.add(new Nonfic(isbn, title, author, extra));
            }
            cout << "Book added." << endl;
        }
        else if (choice == 3) {
            string isbn;
            cout << "ISBN: ";
            cin >> isbn;
            if (fiction.del(isbn))
                cout << "Book deleted." << endl;
            else if (nonfiction.del(isbn))
                cout << "Book deleted." << endl;
            else
                cout << "Book not found." << endl;
        }
        else if (choice == 4) {
            Book *b = ask();
            if (b != NULL)
                b->show();
        }
        else if (choice == 5)
            fiction.show();
        else if (choice == 6)
            nonfiction.forward();
        else if (choice == 7)
            nonfiction.backward();
        else if (choice == 8) {
            Book *b = ask();
            if (b == NULL)
                continue;
            if (b->isavail()) {
                b->setavail(false);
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
            Book *b = ask();
            if (b == NULL)
                continue;
            if (b->isavail()) {
                cout << "This book is not borrowed." << endl;
                continue;
            }
            b->setavail(true);
            returned.push(b->getisbn(), b->gettitle());
            cout << "Book returned." << endl;
            if (!b->getqueue()->empty()) {
                Student next = b->getqueue()->dequeue();
                b->setavail(false);
                cout << "Book given to:" << endl;
                next.show();
            }
        }
        else if (choice == 10) {
            returned.peek();
            returned.show();
        }
        else if (choice == 11) {
            Book *b = ask();
            if (b != NULL)
                reserve(b);
        }
        else if (choice == 12) {
            Book *b = ask();
            if (b == NULL)
                continue;
            if (b->getqueue()->empty())
                cout << "No one is waiting." << endl;
            else if (!b->isavail())
                cout << "Book is still borrowed." << endl;
            else {
                Student next = b->getqueue()->dequeue();
                b->setavail(false);
                cout << "Book given to:" << endl;
                next.show();
            }
        }
        else if (choice == 13) {
            Book *b = ask();
            if (b != NULL)
                b->getqueue()->show();
        }
        else if (choice != 14)
            cout << "Invalid choice." << endl;
    }
    cout << "Goodbye." << endl;
    return 0;
}