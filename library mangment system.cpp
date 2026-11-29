#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Book
{

protected:
    double price;
    string title;
    string author;
    string ISBN;
public:
    Book(string title,string author, string ISBN, double price)
    {
        this->price = price;
        this->title=title;
        this->author=author;
        this->ISBN=ISBN;
    }
    string getauthorName()
    {
        return author;
    }
    string getTitleOfBook()
    {
        return title;
    }
    double getPrice()
    {
        return price;
    }

    virtual void displayinfo()=0;
    //******
    virtual ~Book() = default;
};
class PhysicalBook : public Book
{
private:
    int copies;
    int pages;
    string shelf;
public:
    PhysicalBook(string t,string a, string I, double p,int pages, string s,int co):Book(t,a,I,p)
    {
        this->pages=pages;
        copies=co;
        shelf=s;
    }
    int getCopies()
    {
        return copies;
    }
    void displayinfo() override
    {
        cout<<"book title ==> "<<title<<endl
            <<"book author ==> "<<author<<endl
            <<"ISBN ==> "<<ISBN<<endl
            <<"book price ==> "<<price<<endl
            <<"book pages ==> "<<pages <<endl
            <<"shelf ==> "<<shelf<<endl
            <<"number of available copies ==> "<<copies<<endl;
    }
    bool updateCopies(int quantity)
    {
        if( quantity == 0)
        {
            return false;
        }
        if(quantity>0)
        {
            copies+=quantity;
            return true;
        }
        else
        {

            if(copies<(-quantity))
            {
                return false;
            }
            copies+=quantity;
            return true;
        }
    }

};
class E_Book : public Book
{
private:
    double sizeOfMB;
    string FileFormat;
public:
    E_Book(string t,string a, string I,double p, double s,string F ):Book(t,a,I,p)
    {
        sizeOfMB = s;
        FileFormat = F;
    }
    void displayinfo() override
    {
        cout<<"book title ==> "<<title <<endl
            <<"book author ==> "<<author<<endl
            <<"ISBN ==> "<<ISBN <<endl
            <<"book price ==> "<<price<<endl
            <<"book size by MB ==> "<<sizeOfMB<<endl
            <<"File format is ==>"<<FileFormat<<endl;
    }

};
class Audio_Book : public Book
{
private:
    float duration;
    float size;
public:
    Audio_Book(string t, string a,string I, double p, float size, float duration) : Book(t,a,I,p)
    {
        this->size = size;
        this-> duration = duration;
    }

    void displayinfo() override
    {
        cout<<"book title ==> "<<title<<endl
            <<"book author ==> "<<author<<endl
            <<"ISBN ==> "<<ISBN<<endl
            <<"book price ==> "<<price<<endl
            <<"size book "<< size <<" MB " <<endl
            <<"duration of book "<< duration <<" min " <<endl ;
    }
};
class library
{
private:
    vector<Book*>books;
public:
    int getNumberOfBooks()
    {
        return books.size();
    }
    void addBook(Book* book)
    {
        books.push_back(book);
    }
    void displayBooks()
    {
        if(books.empty())
        {
            cout<<"there is not books yet\n";
            return;
        }
        cout<<"===========================\n";
        for(Book*book:books)
        {
            book->displayinfo();
            cout<<"\n________________________\n";
        }
        cout<<"\n=================================\n";
    }
    void SearchByAuthor(string authorName)
    {
        if(books.empty())
        {
            cout<<"there is not books yet\n";
            return;
        }

        bool found = false;
        for(Book* book:books)
        {
            if(book->getauthorName() == authorName)
            {
                cout<<"=============================\n";
                book->displayinfo();
                cout<<"\n===========================\n";
                found = true;
            }
        }
        if(!found)
        {
            cout<<"there is not books for this author\n";
        }
    }
    Book* SearchBytitle(string titleOfBook)
    {
        for(Book* book:books)
        {
            if(book->getTitleOfBook() == titleOfBook)
            {

                return book;
            }
        }
        return nullptr;
    }
    bool isTitleBookExists(string title)
    {
        for(Book* book:books)
        {
            if(book->getTitleOfBook() == title)
            {

                return true;
            }
        }
        return false;
    }
    //*****
    virtual ~library()
    {
        for(Book*book : books)
        {
            delete book;
        }
    }

};
class User
{
private:
    string username;
    string userpass;
public:
    User(string username, string userpass)
    {
        this->username = username;
        this->userpass = userpass;
    }
    string getUsername()
    {
        return username;
    }
    string getUserpass()
    {
        return userpass;
    }
   virtual void Dashboard() = 0;
   virtual ~User() = default;
};
class Admin : public User
{
private:
    library &mylibrary;
public:
    Admin(string username, string userpass, library&mylib) : User(username,userpass) , mylibrary(mylib) {}

    void Dashboard() override
    {
        int choice;
        do
        {
            cout << "========================================\n"
                 << "       Welcome, Administrator!\n"
                 << "  Manage your library system efficiently.\n"
                 << "  Please select an option from the menu.\n"
                 << "========================================\n";
            cout <<"1- Add Physical book\n";
            cout <<"2- Add E-book\n";
            cout <<"3- Add Audio_Book\n";
            cout <<"4- Display all books\n";
            cout <<"5- View sales\n";
            cout <<"6- Add employee\n";
            cout <<"7- return\n";
            cout <<"Enter your Choice: ";
            cin >>choice;
            if(choice == 1)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                double price;
                int pages;
                int copies;
                string shelf;
                cout <<"Enter Book Data: \n";

                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"price: ";
                cin >>price;
                cout <<"pages: ";
                cin >>pages;
                cout <<"shelf: ";
                cin >>shelf;
                do
                {
                    cout<<"copies: ";
                    cin>>copies;
                    cout<<(copies <= 0 ? "invalid number please enter a positive number":"");
                }
                while(copies <= 0);
                mylibrary.addBook(new PhysicalBook(title,author,isbn,price,pages,shelf,copies));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 2)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                string fileformat;
                double price;
                double sizeByMB;
                cout <<"Enter Book Data: \n";
                cin.ignore();
                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"sizeByMB: ";
                cin >>sizeByMB;
                cout<<"price: ";
                cin>>price;
                cout<<"fileformat: ";
                cin>>fileformat;
                mylibrary.addBook(new E_Book(title,author,isbn,price,sizeByMB,fileformat));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 3)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                float duration;
                double price;
                float sizeByMB;
                cout <<"Enter Book Data: \n";
                cin.ignore();
                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"sizeByMB: ";
                cin >>sizeByMB;
                cout<<"price: ";
                cin>>price;
                cout<<"duration: ";
                cin>>duration;
                mylibrary.addBook(new Audio_Book(title,author,isbn,price,sizeByMB,duration));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 4)
            {
                mylibrary.displayBooks();
            }
            else if (choice == 5)
            {
                sales.viewSales();

            }
            else if(choice == 6)
            {
                string employeename;
                cout<<"Enter the new employee's username: ";
                cin>> employeename;
                string employeepass;
                cout<<"create a password for this employee: ";
                cin>> employeepass;
                bool usernameexist = false;
                for(User* user:users)
                {
                    if(user->getUsername() == employeename)
                    {
                        usernameexist = true;
                        break;
                    }
                }
                if(usernameexist)
                {
                    cout<<"this employee name already exists\n";
                }
                else
                {
                    users.push_back(new Employee(employeename,employeepass));
                    cout<<"Employee data has been added successfully.\n";
                }

            }
            else if(choice == 7)
            {
                cout<<"returning to main menu... \n";
            }
            else
            {
                cout<<"invalid choice, please try again\n";
            }
        }
        while(choice != 7);
    }

};
class Employee : public User
{
private:
    library &mylibrary;
public:
    Employee(string username, string userpass, library&mylib) : User(username,userpass) , mylibrary(mylib)
    {}

    void Dashboard() override
    {
        int choice;
        do
        {
            cout <<"============================\n"
                 <<"    Welcome ,Employee!      \n"
                 <<"============================\n";
            cout <<"choose what you want to do\n";
            cout <<"1- Add Physical book\n";
            cout <<"2- Add E-book\n";
            cout <<"3- Add Audio_Book\n";
            cout <<"4- Display all books\n";
            cout <<"5- return\n";
            cout <<"Enter your Choice: ";
            cin >>choice;
            if(choice == 1)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                double price;
                int pages;
                int copies;
                string shelf;
                cout <<"Enter Book Data: \n";
                cin.ignore();
                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"price: ";
                cin >>price;
                cout <<"pages: ";
                cin >>pages;
                cout <<"shelf: ";
                cin >>shelf;
                do
                {
                    cout<<"copies: ";
                    cin>>copies;
                    cout<<(copies <= 0 ? "invalid number please enter a positive number":"");
                }
                while(copies <= 0);
                mylibrary.addBook(new PhysicalBook(title,author,isbn,price,pages,shelf,copies));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 2)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                string fileformat;
                double price;
                double sizeByMB;
                cout <<"Enter Book Data: \n";
                cin.ignore();
                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"sizeByMB: ";
                cin >>sizeByMB;
                cout<<"price: ";
                cin>>price;
                cout<<"file format: ";
                cin>>fileformat;
                mylibrary.addBook(new E_Book(title,author,isbn,price,sizeByMB,fileformat));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 3)
            {
                string title;
                string author;
                string isbn = to_string(mylibrary.getNumberOfBooks());
                float duration;
                double price;
                float sizeByMB;
                cout <<"Enter Book Data: \n";
                cin.ignore();
                do
                {
                    cout <<"title: ";
                    getline(cin,title);
                    cout<<((mylibrary.isTitleBookExists(title))?"this book already exists, please enter a different title.\n":"");
                }
                while(mylibrary.isTitleBookExists(title));
                cout <<"author: ";
                getline(cin,author);
                cout <<"sizeByMB: ";
                cin >>sizeByMB;
                cout<<"price: ";
                cin>>price;
                cout<<"duration: ";
                cin>>duration;
                mylibrary.addBook(new Audio_Book(title,author,isbn,price,sizeByMB,duration));
                cout <<"Book Added Successfully\n";
            }
            else if(choice == 4)
            {
                mylibrary.displayBooks();
            }
            else if(choice == 5)
            {
                cout<<"returning to main menu... \n";
            }
            else
            {
                cout<<"invalid choice, please try again\n";
            }
        }
        while(choice != 5);
    }

};
class Customer : public User
{
private:
    library &mylibrary;
public:
    Customer(string username, string userpass, library&mylib) : User(username,userpass) , mylibrary(mylib)
    {}

    void Dashboard() override
    {
        int choice;
        do
        {
            cout <<"=================================================\n"
                 <<"   Dear customer, Welcome to our Library system   \n"
                 <<"================================================\n";
            cout <<"choose what you want to do\n";
            cout <<"1- search by author\n";
            cout <<"2- buy book\n";
            cout <<"3- Display all books\n";
            cout <<"4- return\n";
            cout <<"Enter your Choice: ";
            cin >>choice;
            if(choice == 1)
            {
                string authorName;
                cout<<"Enter the author name : ";
                cin.ignore();
                getline(cin,authorName);
                mylibrary.SearchByAuthor(authorName);
            }
            else if(choice == 2)
            {
                sales.sell();

            }
            else if(choice == 3)
            {
                mylibrary.displayBooks();
            }
            else if(choice == 4)
            {
                cout<<"returning to main menu... \n";
            }
            else
            {
                cout<<"invalid choice, please try again\n";
            }
        }
        while(choice != 4);

    }

};
class Sales
{
private:
    library &mylibrary;
    double totalRevenue;
    int totalSalesCount;
public:
    Sales( library &mylib) : mylibrary(mylib)
    {
        totalRevenue = 0;
        totalSalesCount = 0;
    }


    bool sell()
    {
        string booktitle;
        cout<<"Enter book title you search about it : ";
        cin.ignore();
        getline(cin,booktitle);
        Book* book = mylibrary.SearchBytitle(booktitle);
        if( book == nullptr)
        {
            cout<<"there is not book with this title\n";
            return false;
        }
        else
        {
            string buy;
            do
            {
                cout<< "price: " <<book->getPrice();
                cout<<" do you want buy it ? (yes/no)";
                cin>> buy;
                if(buy == "yes")
                {
                    PhysicalBook* physical = dynamic_cast<PhysicalBook*>(book);
                    if(physical != nullptr)
                    {
                        int copies;
                        bool valide = false;
                        do
                        {
                            do
                            {
                                cout<<"how many copies do you want? ";
                                cin>>copies;
                                if(physical->getCopies()== 0)
                                {
                                    cout<<"The available stock for this book has run out.\nOnce more copies become available, updates will appear on the website.\n";
                                    return false;
                                }
                                if(copies<= 0)
                                {
                                    cout <<"invalid quantity! please enter a positive number.\n";
                                }
                            }
                            while(copies<=0);
                            cout<<"===========================\n";
                            physical->displayinfo();
                            cout<<"============================\n";
                            valide = physical->updateCopies(-copies);
                            if(valide)
                            {
                                double total = copies*physical->getPrice();
                                cout<<"_________________________________________\n";
                                cout<<"total :"<<total<<endl;
                                cout<<"Your order has been placed successfully.\n"
                                    <<"Payment method: Cash on Delivery.\n"
                                    << "Please pay "<< total <<" EGP upon delivery.\n"
                                    <<"____________________________________________\n";
                                totalRevenue+=total;
                                totalSalesCount++;
                                return true;
                            }
                            else
                            {
                                cout<<"Insufficient stock! Only "<< physical->getCopies()<<"copies are available.\n"
                                    <<"Please enter a smaller quantity.\n";
                            }
                        }
                        while(!valide);

                    }
                    else
                    {
                        cout<<"=================================\n";
                        book->displayinfo();
                        cout<<"=================================\n";
                        cout<<"______________________________________\n";
                        cout<<"total : "<<book->getPrice()<<endl;
                        cout<<"Your order has been placed successfully.\n";
                        cout<< "Your purchase has been initiated successfully!\n";
                        cout<< "Please complete your payment via bank transfer.\n";
                        cout<< "Your digital copy will be available after payment confirmation.\n"
                            <<"___________________________________________________________________\n";
                        totalRevenue+= book->getPrice();
                        totalSalesCount++;
                        return true;
                    }
                }
                else if( buy == "no")
                {
                    cout<<"purchase cancelled.\n" ;
                    return false;

                }
                else
                {
                    cout<<"invalide choice please inter (yes/no)\n";
                }
            }
            while(buy != "yes" && buy != "no");

        }
        return false;

    }


    void viewSales()
    {
        cout<<"=========================\n"
            <<"      sales summary      \n"
            <<"=========================\n"
            <<"total Revenue: "<<totalRevenue <<" EGP\n"
            << "total sales: "<<totalSalesCount<<" Successful\n";
    }

};




class LibrarySystem
{
private:
    vector<User*>users;
    library mylibrary;
    Sales sales;
public:
    //sales object
    LibrarySystem():sales(mylibrary)
    {
        users.push_back(new Admin("admin","admin26"));
    }


    Users* logindashbord()
    {
        int choice;
        do
        {
            cout <<"============================\n"
                 <<"   Welcome to our Library\n"
                 <<"============================\n";
            cout <<"1- login\n";
            cout <<"2- Create Customer Account\n";
            cout <<"3- Exit\n";
            cout <<"Enter your Choice: ";
            cin >>choice;
            if(choice == 1)
            {
                string username;
                cout<<"enter your user name : ";
                cin>> username;
                string userpass;
                cout<<"Enter your user password: ";
                cin>> userpass;
                bool found = false;
                for(User*user : users)
                {
                    if(user->getUsername() == username && user->getUserpass()== userpass)
                    {
                        found = true;
                        return user;
                    }
                }
                if(!found)
                {
                    cout<<"Invalid user name or password. please try again. \n";
                }

            }
            else if(choice == 2)
            {
                bool usernameExists = false;
                string username;
                string userpass;
                do
                {
                    usernameExists = false;
                    cout<<"enter your user name : ";
                    cin>> username;
                    cout<<"Enter your user password: ";
                    cin>> userpass;
                    for(User*user : users)
                    {
                        if(user->getUsername() == username )
                        {
                            cout<<"there is already an account with user name\n";
                            usernameExists = true;
                            break;
                        }
                    }
                }
                while(usernameExists);
                users.push_back(new Customer(username, userpass));
                cout<<"account created successfully\n";
            }
            else if(choice == 3)
            {
                cout<<"thanks for using our library system\n";
                return nullptr;
            }
            else
            {
                cout<<"invalid choice, please try again\n";
            }

        }
        while(choice != 3);
        return nullptr;
    }
    //*****
    virtual ~LibrarySystem()
    {
        for(User*user : users)
        {
            delete user;
        }
    }

};

int main()
{
    LibrarySystem system;
    while (true)
    {
        User*currentUser = system.logindashbord();
        if(currentUser == nullptr)
        {
            break;
        }
        currentUser->Dashboard();
    }
    return 0;


}
