#include<iostream>
#include<vector>
#include<fstream>

using namespace std;

struct user {
    string username;
    string password;
};
struct item
{
    string name;
    double price;
    string description;
    string seller;
};

class marketplace {
    public:
    vector<item> posts;

    void mainMenu() {
        string buyORsell;
        cout<<"Welcome to the BLACK market place\nWhat are you upto"<<endl<<endl;
        for(int i=0; i<posts.size(); i++) {
            cout<<posts[i].name<<" "<<posts[i].price<<endl;
        }
        cout<<"Buy\nSell";
        cin>>buyORsell;
        if(buyORsell == "Buy") {
            buy();
        } else if(buyORsell == "Sell") {
            sell();
        } else {
            cout<<"HHHAHAHHA blud doesnt know how to type stupid fella. "<<endl;
        }
    }
    void sell(){
        item post;
        cout<<"Enter your Name of the product : ";
        cin>>post.name;
        cout<<"Enter the price : ";
        cin>>post.price;
        cout<<"Enter the description : ";
        cin.ignore();
        getline(cin, post.description);
        cout<<"Enter your name : ";
        cin.ignore();
        getline(cin, post.seller);

        posts.push_back(post);
        mainMenu();
    }

    void buy() {
        mainMenu();
    }
};


class loggingNregistery {
    public:
    marketplace mp;

    vector<user> person;
    vector<item> good;

    vector<user> loadUsersFromFile() {
        vector<user> users;
        ifstream in("users.txt");
        user u;
        while (in >> u.username >> u.password) {
            users.push_back(u);
        }
        in.close();
        return users;
    }
    
    void saveUsersToFile(const vector<user>& users) {
        ofstream out("users.txt");
        for (const user& u : users) {
            out << u.username << " " << u.password << endl;
        }
        out.close();
    }

    void regester() {
        user regestering;
        cout<<"Enter your username : ";
        cin>>regestering.username;
        cout<<endl<<"Enter your password : ";
        cin>>regestering.password;

        person.push_back(regestering);

        saveUsersToFile(person);
        cout<<"user regestration success"<<endl;

        mp.mainMenu();
    }

    void login() {
        string u,p;
        cout<<"Enter your username : ";
        cin>>u;
        cout<<endl<<"Enter your password : ";
        cin>>p;
        for (const user& usr : person) {
            if (usr.username == u && usr.password == p) {
                cout << "Login successful!\n";
                mp.mainMenu();
                return;
            }
        }
        cout<<"False username or password"<<endl;
    }

    void loginMenu() {
        int choice;
        cout<<"New User/ \n1. Sign up\n2. Sign in"<<endl;
        cin>>choice;
        if(choice == 1) {
            regester();
        } else if (choice == 2) {
            login(); 
        }
        else{
            cout<<"invalid option";
        }
    }
};


int main() {
    //cout<<"Hello World";
    marketplace mp;
    loggingNregistery logging;
    logging.person = logging.loadUsersFromFile();
    logging.loginMenu();
    

    return 0;
}
