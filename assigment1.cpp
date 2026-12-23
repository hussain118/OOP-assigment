#include<iostream>
#include<cstring>
using namespace std;

// constants
const int MAX_USERS = 100;
const int MAX_LISTINGS = 100;
const int MAX_MSGS = 100;
const int MAX_FAVS = 100;


class marketplace;

 class vehicle {
protected:
    const int vehicleid;
    const char brand[30];
    char model[30];
    const int year;
    double price;
    int mileage;
public:
    vehicle(int id, const char* b, const char* m, int y, double p, int mi) : vehicleid(id), year(y) {
        char* bptr = const_cast<char*>(brand); strcpy(bptr, b);
        strcpy(model,m); price=p; mileage=mi;
    }
    virtual ~vehicle() {}
    virtual void display() = 0;
    virtual const char* gettype() = 0;
    void updateprice(double np) { price=np; }
    void updatemileage(int nm) { mileage=nm; }
    int getid() { return vehicleid; }
    double getprice() { return price; }
    const char* getbrand() { return brand; }
};

 class car : public vehicle {
private:
    char bodystyle[20];
    char enginetype[30];
    char transmission[20];
    char fueltype[15];
    int doors;
public:
    car(int id,const char* b,const char* m,int y,double p,int mi,
        const char* style,const char* eng,const char* trans,const char* fuel,int d)
        : vehicle(id,b,m,y,p,mi), doors(d) {
        strcpy(bodystyle,style); strcpy(enginetype,eng);
        strcpy(transmission,trans); strcpy(fueltype,fuel);
    }
    void display() {
        cout<<"car: "<<brand<<" "<<model<<" ("<<year<<")\n";
        cout<<"price: $"<<price<<" mileage: "<<mileage<<" miles\n";
        cout<<"body: "<<bodystyle<<" engine: "<<enginetype<<"\n";
    }
    const char* gettype() { return "car"; }
    double calcins() { return price*0.05; }
    double calcdep(int years) { return price*0.1*years; }
};

 class bike : public vehicle {
private:
    char biketype[20];
    int enginecc;
    char braketype[15];
    char color[20];
    bool hashelmet;
public:
    bike(int id,const char* b,const char* m,int y,double p,int mi,
         const char* type,int cc,const char* brake,const char* col,bool helmet)
        : vehicle(id,b,m,y,p,mi), enginecc(cc), hashelmet(helmet) {
        strcpy(biketype,type); strcpy(braketype,brake); strcpy(color,col);
    }
    void display() {
        cout<<"bike: "<<brand<<" "<<model<<" ("<<year<<")\n";
        cout<<"price: $"<<price<<" mileage: "<<mileage<<" miles\n";
        cout<<"type: "<<biketype<<" engine: "<<enginecc<<"cc\n";
    }
    const char* gettype() { return "bike"; }
    double calcins() { return price*0.03; }
    double calcdep(int years) { return price*0.15*years; }
};

 class listing {
private:
    const int listingid;
    vehicle* veh;   // composition
    int sellerid;
    char status[15];
    char dateposted[11];
    int views;
public:
    listing(int id, vehicle* v, int sid, const char* date) : listingid(id), veh(v), sellerid(sid), views(0) {
        strcpy(status,"pending"); strcpy(dateposted,date);
    }
    listing(const listing& other) : listingid(other.listingid), sellerid(other.sellerid), views(other.views) {
        strcpy(status,other.status); strcpy(dateposted,other.dateposted);
        if(dynamic_cast<car*>(other.veh)) {
            car* c = dynamic_cast<car*>(other.veh);
            veh = new car(*c);
        } else if(dynamic_cast<bike*>(other.veh)) {
            bike* b = dynamic_cast<bike*>(other.veh);
            veh = new bike(*b);
        } else veh=nullptr;
    }
    ~listing() { delete veh; }
    void approve() { strcpy(status,"approved"); }
    void reject() { strcpy(status,"rejected"); }
    void incviews() { views++; }
    void display() {
        cout<<"listing id: "<<listingid<<" status: "<<status<<"\n";
        veh->display();
        cout<<"seller id: "<<sellerid<<" views: "<<views<<"\n";
    }
    int getid() { return listingid; }
    int getsellerid() { return sellerid; }
    const char* getstatus() { return status; }
    vehicle* getveh() { return veh; }
};

 class message {
private:
    const int msgid;
    int senderid;
    int receiverid;
    int listingid;
    char content[500];
    char timestamp[20];
public:
    message(int id,int s,int r,int l,const char* msg,const char* time) : msgid(id), senderid(s), receiverid(r), listingid(l) {
        strcpy(content,msg); strcpy(timestamp,time);
    }
    void display() const {    
        cout<<"from:"<<senderid<<" to:"<<receiverid<<" at "<<timestamp<<"\n";
        cout<<"msg:"<<content<<"\n";
    }
    int getid() const { return msgid; }
};

 class favorite {
private:
    const int favid;
    int buyerid;
    int listingid;
    char dateadded[11];
    bool alert;
public:
    favorite(int id,int bid,int lid,const char* date) : favid(id), buyerid(bid), listingid(lid), alert(false) {
        strcpy(dateadded,date);
    }
    void togglealert() { alert=!alert; }
    int getlistingid() const { return listingid; }
    int getfavid() const { return favid; }
    void displayinfo(const marketplace& mkt) const;  
};

 class marketplace {
private:
    user* users[MAX_USERS];
    listing listings[MAX_LISTINGS];
    message msgs[MAX_MSGS];
    int usercount;
    int listcount;
    int msgcount;
    static int totallistings;
    static int totalusers;
public:
    marketplace() { usercount=0; listcount=0; msgcount=0; }
    static int gettotallistings() { return totallistings; }
    static int gettotalusers() { return totalusers; }
    void adduser(user* u) { if(usercount<MAX_USERS) { users[usercount++]=u; totalusers++; } }
    void addlisting(listing l) { if(listcount<MAX_LISTINGS) { listings[listcount++]=l; totallistings++; } }
    void addmsg(message m) { if(msgcount<MAX_MSGS) msgs[msgcount++]=m; }
    listing* findlisting(int id) { for(int i=0;i<listcount;i++) if(listings[i].getid()==id) return &listings[i]; return nullptr; }
    void searchbybrand(const char* brand) {
        cout<<"searching brand "<<brand<<":\n";
        for(int i=0;i<listcount;i++) if(strcmp(listings[i].getveh()->getbrand(),brand)==0) listings[i].display();
    }
    void filterbyprice(double min, double max) {
        cout<<"price between $"<<min<<" and $"<<max<<":\n";
        for(int i=0;i<listcount;i++) { double p=listings[i].getveh()->getprice(); if(p>=min && p<=max) listings[i].display(); }
    }
    void updatelisting(int id, double np) { listing* l=findlisting(id); if(l) { l->getveh()->updateprice(np); cout<<"updated\n"; } }
    void deletelisting(int id) {
        for(int i=0;i<listcount;i++) if(listings[i].getid()==id) {
            for(int j=i;j<listcount-1;j++) listings[j]=listings[j+1];
            listcount--; totallistings--; cout<<"deleted\n"; return;
        }
    }
    void approvelisting(int id) { listing* l=findlisting(id); if(l) l->approve(); }
    void removelisting(int id) { deletelisting(id); }
    void displaylisting(int id) const { for(int i=0;i<listcount;i++) if(listings[i].getid()==id) listings[i].display(); }
    int getlistcount() const { return listcount; }
    const listing& getlisting(int i) const { return listings[i]; }
    int getmsgcount() const { return msgcount; }
};

// static members
int marketplace::totallistings = 0;
int marketplace::totalusers = 0;

 class user {
private:
    int userid;
    char name[50];
    char email[50];
    char phone[15];
    char password[20];
    char regdate[11];
public:
    user() { userid=0; name[0]=email[0]=phone[0]=password[0]=regdate[0]='\0'; }
    user(int id, const char* n, const char* e, const char* p, const char* pw, const char* date) : userid(id) {
        strcpy(name,n); strcpy(email,e); strcpy(phone,p); strcpy(password,pw); strcpy(regdate,date);
    }
    user(const user& other) : userid(other.userid) {
        strcpy(name,other.name); strcpy(email,other.email); strcpy(phone,other.phone);
        strcpy(password,other.password); strcpy(regdate,other.regdate);
    }
    int getid() const { return userid; }
    const char* getname() const { return name; }
    const char* getemail() const { return email; }
    void setphone(const char* p) { strcpy(phone,p); }
    void setpassword(const char* pw) { strcpy(password,pw); }
    void login() { cout<<"user "<<name<<" logged in\n"; }
    void logout() { cout<<"user "<<name<<" logged out\n"; }
    void updateprofile(const char* n, const char* e, const char* p) { strcpy(name,n); strcpy(email,e); strcpy(phone,p); }
    void changepassword(const char* old, const char* newp) {
        if(strcmp(password,old)==0) { strcpy(password,newp); cout<<"password changed\n"; }
        else cout<<"wrong old password\n";
    }
    virtual ~user() {}
};

 class buyer : public user {
private:
    favorite favs[MAX_FAVS];
    int favcount;
    int sentmsgids[MAX_MSGS];
    int sentcount;
    char buyertype[20];
public:
    buyer() : user() { favcount=0; sentcount=0; strcpy(buyertype,"regular"); }
    buyer(int id,const char* n,const char* e,const char* p,const char* pw,const char* date,const char* type)
        : user(id,n,e,p,pw,date) { favcount=0; sentcount=0; strcpy(buyertype,type); }
    buyer(const buyer& other) : user(other) {
        favcount=other.favcount; sentcount=other.sentcount; strcpy(buyertype,other.buyertype);
        for(int i=0;i<favcount;i++) favs[i]=other.favs[i];
        for(int i=0;i<sentcount;i++) sentmsgids[i]=other.sentmsgids[i];
    }
    void addfav(int lid, const char* date) {
        if(favcount<MAX_FAVS) { favorite newf(favcount+1000, getid(), lid, date); favs[favcount++]=newf; cout<<"fav added\n"; }
    }
    void removefav(int fid) {
        for(int i=0;i<favcount;i++) if(favs[i].getfavid()==fid) {
            for(int j=i;j<favcount-1;j++) favs[j]=favs[j+1];
            favcount--; cout<<"fav removed\n"; return;
        }
    }
    void viewfavs(const marketplace& mkt) const {  / 
        cout<<"favorites of "<<getname()<<":\n";
        for(int i=0;i<favcount;i++) { int lid=favs[i].getlistingid(); mkt.displaylisting(lid); }
    }
    void sendmsg(int recid, int lid, const char* content, marketplace& mkt) {
        int newid=mkt.getmsgcount()+1;
        message msg(newid, getid(), recid, lid, content, "01-01-2025");
        mkt.addmsg(msg);
        sentmsgids[sentcount++]=newid;
        cout<<"msg sent\n";
    }
    int getfavcount() const { return favcount; }
};

 class seller : public user {
private:
    int listingids[MAX_LISTINGS];
    int listcount;
    int recmsgids[MAX_MSGS];
    int reccount;
    char sellertype[20];
public:
    seller() : user() { listcount=0; reccount=0; strcpy(sellertype,"individual"); }
    seller(int id,const char* n,const char* e,const char* p,const char* pw,const char* date,const char* type)
        : user(id,n,e,p,pw,date) { listcount=0; reccount=0; strcpy(sellertype,type); }
    seller(const seller& other) : user(other) {
        listcount=other.listcount; reccount=other.reccount; strcpy(sellertype,other.sellertype);
        for(int i=0;i<listcount;i++) listingids[i]=other.listingids[i];
        for(int i=0;i<reccount;i++) recmsgids[i]=other.recmsgids[i];
    }
    void postlist(vehicle* v, const char* date, marketplace& mkt) {
        int newid=mkt.getlistcount()+1;
        listing newl(newid, v, getid(), date);
        mkt.addlisting(newl);
        listingids[listcount++]=newid;
        cout<<"listing posted\n";
    }
    void updatelist(int lid, double newprice, marketplace& mkt) { mkt.updatelisting(lid, newprice); }
    void deletelist(int lid, marketplace& mkt) {
        mkt.deletelisting(lid);
        for(int i=0;i<listcount;i++) if(listingids[i]==lid) {
            for(int j=i;j<listcount-1;j++) listingids[j]=listingids[j+1];
            listcount--; break;
        }
    }
    void viewmsgs(marketplace& mkt) {  }
};

 class admin : public user {
private:
    char adminlevel[20];
    char permissions[100];
    char actionlog[100][100];
    int logcount;
    char lastlogin[11];
public:
    admin() : user() { logcount=0; strcpy(adminlevel,"super"); strcpy(permissions,"all"); lastlogin[0]='\0'; }
    admin(int id,const char* n,const char* e,const char* p,const char* pw,const char* date,const char* level)
        : user(id,n,e,p,pw,date) { logcount=0; strcpy(adminlevel,level); strcpy(permissions,"all"); strcpy(lastlogin,date); }
    void approvelist(int lid, marketplace& mkt) {
        mkt.approvelisting(lid);
        char entry[100]; sprintf(entry,"approved listing %d",lid); strcpy(actionlog[logcount++],entry);
    }
    void removelist(int lid, marketplace& mkt) {
        mkt.removelisting(lid);
        char entry[100]; sprintf(entry,"removed listing %d",lid); strcpy(actionlog[logcount++],entry);
    }
    void viewalllists(marketplace& mkt) const {
        cout<<"all listings:\n";
        for(int i=0;i<mkt.getlistcount();i++) mkt.getlisting(i).display();
    }
    void generatereport(marketplace& mkt) const {  }
};

 void favorite::displayinfo(const marketplace& mkt) const {
    cout<<"favorite id: "<<favid<<" for listing: "; mkt.displaylisting(listingid);
}

 int main() {
    marketplace mkt;

    buyer b1(1,"ali","ali@mail.com","03001234567","pass123","01-01-2025","premium");
    seller s1(2,"sara","sara@mail.com","03007654321","seller123","02-01-2025","dealer");
    admin a1(3,"admin","admin@mail.com","03001112233","admin123","01-01-2025","super");

    mkt.adduser(&b1); mkt.adduser(&s1); mkt.adduser(&a1);

    car* c1=new car(101,"toyota","corolla",2020,15000,50000,"sedan","1.8L","auto","petrol",4);
    bike* b2=new bike(102,"honda","cbr",2021,8000,10000,"sport",600,"disc","red",true);

    s1.postlist(c1,"03-01-2025",mkt);
    s1.postlist(b2,"04-01-2025",mkt);

    a1.approvelist(1,mkt); a1.approvelist(2,mkt);

    mkt.searchbybrand("toyota");
    mkt.filterbyprice(5000,20000);

    b1.addfav(1,"05-01-2025");
    b1.viewfavs(mkt);

    b1.sendmsg(2,1,"is this still available?",mkt);

    s1.updatelist(1,14000,mkt);

    cout<<"total listings: "<<marketplace::gettotallistings()<<endl;

    return 0;
}