#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ================= User Node =================

class User
{
public:
    int id;
    string name;
    string password;
    string contact;
    int userType; // 1 = Owner/User, 2 = Admin

    User* pNext;
};

// ================= User Linked List =================

class UserList
{
public:
    User* pHead;
    User* pTail;

    UserList()
    {
        pHead = NULL;
        pTail = NULL;
    }

    // Attach node at the end of the linked list
    void attach(User* pnn)
    {
        pnn->pNext = NULL;

        if (pHead == NULL)
        {
            pHead = pnn;
            pTail = pnn;
        }
        else
        {
            pTail->pNext = pnn;
            pTail = pnn;
        }
    }

    ~UserList()
    {
        User* pTrav = pHead;

        while (pHead != NULL)
        {
            pHead = pHead->pNext;
            delete pTrav;
            pTrav = pHead;
        }
    }

    // Display all users in the linked list
    void displayUsers()
    {
        User* pTrav = pHead;

        while (pTrav != NULL)
        {
            cout << "ID: " << pTrav->id;
            cout << " Name: " << pTrav->name;
            cout << " Password: " << pTrav->password;
            cout << " Contact: " << pTrav->contact;
            cout << " User Type: " << pTrav->userType << endl;

            pTrav = pTrav->pNext;
        }
    }

    void displayOwners()
    {
        User* pTrav = pHead;

        while (pTrav != NULL)
        {
            if (pTrav->userType == 1)
            {
                cout << "ID: " << pTrav->id;
                cout << " Name: " << pTrav->name;
                cout << " Password: " << pTrav->password;
                cout << " Contact: " << pTrav->contact;
                cout << " User Type: " << pTrav->userType << endl;
            }
            pTrav = pTrav->pNext;
        }
    }




    // Read users from file and store them in linked list
    void readFromFile()
    {

        ifstream file;
        file.open("users.txt");

        if (!file.is_open())
        {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        int lineNumber = 0;

        while (getline(file, line))
        {
            // Skip first line because it is the header
            if (lineNumber == 0)
            {
                lineNumber++;
                continue;
            }

            string temp[5];
            int k = 0;

            // Split line by comma
            for (size_t i = 0; i < line.length(); i++)
            {
                if (line[i] == ',')
                {
                    k++;
                }
                else
                {
                    temp[k] += line[i];
                }
            }

            // Create new node
            User* pnn = new User;

            pnn->id = stoi(temp[0]);
            pnn->name = temp[1];
            pnn->password = temp[2];
            pnn->contact = temp[3];
            pnn->userType = stoi(temp[4]);
            pnn->pNext = NULL;

            // Attach node to linked list
            attach(pnn);

            lineNumber++;
        }

        file.close();
    }


    void saveUsersToFile()
    {
        ofstream file;
        file.open("users.txt");

        if (!file.is_open())
        {
            cout << "Cannot open users file for writing!" << endl;
            return;
        }

        file << "ID,NAME,PASSWORD,CONTACT,USERTYPE" << endl;

        User* pTrav = pHead;

        while (pTrav != NULL)
        {

            file << pTrav->id << ",";
            file << pTrav->name << ",";
            file << pTrav->password << ",";
            file << pTrav->contact << ",";
            file << pTrav->userType << endl;

            pTrav = pTrav->pNext;
        }

        file.close();
    }

    User* login()
    {
        system("cls");
        int userId;
        string password;

        cout << "UserId: ";
        cin >> userId;
        cout << "Password: ";
        cin >> password;
        cout << endl;

        User* pTrav = pHead;

        while (pTrav != NULL)
        {
            if (userId == pTrav->id && password == pTrav->password)
            {
                return pTrav;
            }
            pTrav = pTrav->pNext;
        }

        return NULL;

    }

    void logout(User*& currentUser)
    {
        system("cls");

        currentUser = NULL;
        cout << "Logged out successfully." << endl;
    }

    int getNextUserId()
    {
        if (pHead == NULL)
        {
            return 1;
        }
        return pTail->id + 1;
    }
    void addUser()
    {
        User* pnn;
        pnn = new User();
        pnn->id = getNextUserId();
        cout << "Enter name: ";
        cin >> pnn->name;

        cout << "Enter user type (1 = Owner, 2 = Admin): ";
        cin >> pnn->userType;

        cout << "Enter password: ";
        cin >> pnn->password;

        cout << "Enter contact: ";
        cin >> pnn->contact;

        pnn->pNext = NULL;
        attach(pnn);
        saveUsersToFile();

        cout << "User added successfully. New ID = " << pnn->id << endl;

    }

    User* findUserById(int id)
    {
        User* pTrav = pHead;

        while (pTrav != NULL)
        {
            if (pTrav->id == id)
            {
                return pTrav;
            }
            pTrav = pTrav->pNext;
        }

        return NULL;
    }

    void updateOwner()
    {
        int ownerId;

        cout << "Enter owner ID to update: ";
        cin >> ownerId;

        User* pTrav = pHead;

        while (pTrav != NULL)
        {
            if (pTrav->id == ownerId)
            {
                break;
            }

            pTrav = pTrav->pNext;
        }

        if (pTrav == NULL)
        {
            cout << "Owner not found." << endl;
            return;
        }

        if (pTrav->userType != 1)
        {
            cout << "This user is not an owner." << endl;
            return;
        }

        int editName;
        cout << "Do you want to edit name? 1 = Yes, 0 = No: ";
        cin >> editName;

        if (editName == 1)
        {
            cout << "Enter new name: ";
            cin >> pTrav->name;
        }

        int editPass;
        cout << "Do you want to edit password? 1 = Yes, 0 = No: ";
        cin >> editPass;

        if (editPass == 1)
        {
            cout << "Enter new password: ";
            cin >> pTrav->password;
        }

        int editContact;
        cout << "Do you want to edit contact? 1 = Yes, 0 = No: ";
        cin >> editContact;

        if (editContact == 1)
        {
            cout << "Enter new contact: ";
            cin >> pTrav->contact;
        }

        saveUsersToFile();

        cout << "Owner updated successfully." << endl;
    }

    void deleteOwner(int ownerId)
    {


        User* pTrav = pHead;
        User* pB = NULL;


        while (pTrav != NULL)
        {
            if (pTrav->userType == 2 && pTrav->id == ownerId)
            {
                cout << "this is admin" << endl;
                return;
            }
            if (pTrav->id == ownerId && pTrav->userType == 1)
            {
                if (pB == NULL)
                {
                    pHead = pHead->pNext;
                }
                else if (pTrav != pTail)
                {
                    pB->pNext = pTrav->pNext;
                }
                else
                {
                    pB->pNext = NULL;
                    pTail = pB;
                }
                pTrav->pNext = NULL;
                delete pTrav;
                saveUsersToFile();

                cout << "Owner deleted successfully." << endl;
                return;

            }
            pB = pTrav;
            pTrav = pTrav->pNext;
        }
        cout << "Owner not found." << endl;

    }



};

// ============== property Node =============

class Property
{
public:
    int property_Id;
    int owner_Id;
    float Price;
    string Location;
    string Type;
    string Status;
    Property* pNext;
};

class PropertyList
{
public:
    Property* propertyPHead;
    Property* propertyPTail;

    PropertyList()
    {
        propertyPHead = NULL;
        propertyPTail = NULL;
    }

    void attachProperty(Property* pnn)
    {
        pnn->pNext = NULL;

        if (propertyPHead == NULL)
        {
            propertyPHead = pnn;
            propertyPTail = pnn;
        }
        else
        {
            propertyPTail->pNext = pnn;
            propertyPTail = pnn;
        }
    }

    void displayProperties()
    {
        Property* pTrav = propertyPHead;

        while (pTrav != NULL)
        {
            cout << "Property ID: " << pTrav->property_Id;
            cout << " Type: " << pTrav->Type;
            cout << " Location: " << pTrav->Location;
            cout << " Price: " << pTrav->Price;
            cout << " Status: " << pTrav->Status;
            cout << " Owner ID: " << pTrav->owner_Id << endl;

            pTrav = pTrav->pNext;
        }
    }

    void displayOneProperty(Property* pTrav)
    {
        if (pTrav == NULL)
        {
            return;
        }

        cout << "Property ID: " << pTrav->property_Id;
        cout << " Type: " << pTrav->Type;
        cout << " Location: " << pTrav->Location;
        cout << " Price: " << pTrav->Price;
        cout << " Status: " << pTrav->Status;
        cout << " Owner ID: " << pTrav->owner_Id << endl;
    }

    ~PropertyList()
    {
        Property* pTrav = propertyPHead;

        while (propertyPHead != NULL)
        {
            propertyPHead = propertyPHead->pNext;
            delete pTrav;
            pTrav = propertyPHead;
        }
    }

    // Read users from file and store them in linked list
    void readPropertyFromFile()
    {

        ifstream file;
        file.open("properties.txt");

        if (!file.is_open())
        {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        int lineNumber = 0;

        while (getline(file, line))
        {
            // Skip first line because it is the header
            if (lineNumber == 0)
            {
                lineNumber++;
                continue;
            }

            string temp[6];
            int k = 0;

            // Split line by comma
            for (size_t i = 0; i < line.length(); i++)
            {
                if (line[i] == ',')
                {
                    k++;
                }
                else
                {
                    temp[k] += line[i];
                }
            }

            // Create new node
            Property* pnn = new Property;

            pnn->property_Id = stoi(temp[0]);
            pnn->Type = temp[1];
            pnn->Location = temp[2];
            pnn->Price = stof(temp[3]);
            pnn->Status = temp[4];
            pnn->owner_Id = stoi(temp[5]);
            pnn->pNext = NULL;

            // Attach node to linked list
            attachProperty(pnn);

            lineNumber++;
        }

        file.close();
    }

    void savePropertyToFile()
    {
        ofstream file;
        file.open("properties.txt");

        if (!file.is_open())
        {
            cout << "Cannot open property file for writing!" << endl;
            return;
        }

        file << "PROPERTY_ID,TYPE,LOCATION,PRICE,STATUS,OWNER_ID" << endl;

        Property* pTrav = propertyPHead;

        while (pTrav != NULL)
        {
            file << pTrav->property_Id << ",";
            file << pTrav->Type << ",";
            file << pTrav->Location << ",";
            file << pTrav->Price << ",";
            file << pTrav->Status << ",";
            file << pTrav->owner_Id << endl;

            pTrav = pTrav->pNext;
        }

        file.close();
    }

    void browseProperties()
    {
        char useLocation;
        char useType;
        char usePrice;

        string location;
        string type;
        float minPrice;
        float maxPrice;

        cout << "Do you want to filter by location? (y = Yes, n = No): ";
        cin >> useLocation;

        if (useLocation == 'y')
        {
            cout << "Enter location: ";
            cin >> location;
        }

        cout << "Do you want to filter by Type? (y = Yes, n = No): ";
        cin >> useType;

        if (useType == 'y')
        {
            cout << "Enter Type: ";
            cin >> type;
        }

        cout << "Do you want to filter by RangePrice? (y = Yes, n = No): ";
        cin >> usePrice;

        if (usePrice == 'y')
        {
            cout << "Enter MinPrice: ";
            cin >> minPrice;

            cout << "Enter MaxPrice: ";
            cin >> maxPrice;
        }

        Property* pTrav = propertyPHead;
        int flag = 0;

        while (pTrav != NULL)
        {
            if (pTrav->Status == "Available")
            {
                int match = 1;

                if (useLocation == 'y' && pTrav->Location != location)
                {
                    match = 0;
                }

                if (useType == 'y' && pTrav->Type != type)
                {
                    match = 0;
                }

                if (usePrice == 'y' && (pTrav->Price < minPrice || pTrav->Price > maxPrice))
                {
                    match = 0;
                }

                if (match)
                {
                    flag = 1;
                    displayOneProperty(pTrav);
                }
            }
            pTrav = pTrav->pNext;
        }
        if (!flag)
        {
            cout << "No matching properties found." << endl;
        }
    }

    void searchProperty(User* pnn)
    {
        string type;
        int flag = 0;

        cout << "Enter Property type to search: ";
        cin >> type;


        Property* pTrav = propertyPHead;
        while (pTrav != NULL)
        {
            if (pTrav->Type == type && pnn->id == pTrav->owner_Id)
            {
                flag = 1;
                displayOneProperty(pTrav);
            }
            pTrav = pTrav->pNext;
        }

        if (!flag)
        {
            cout << "No property found for this user with this type." << endl;
        }
    }

    int getNextPropertyId()
    {
        if (propertyPHead == NULL)
        {
            return 1;
        }
        return propertyPTail->property_Id + 1;
    }

    Property* findPropertyById(int propertyId)
    {
        Property* pt = propertyPHead;

        while (pt != NULL)
        {
            if (propertyId == pt->property_Id)
            {
                return pt;
            }
            pt = pt->pNext;
        }
        return NULL;
    }

    void addProperty()
    {
        Property* pnn = new Property();
        pnn->property_Id = getNextPropertyId();


        cout << "Enter Location: ";
        cin >> pnn->Location;

        cout << "Enter Type: ";
        cin >> pnn->Type;

        cout << "Enter Price: ";
        cin >> pnn->Price;

        cout << "Enter Owner ID: ";
        cin >> pnn->owner_Id;

        pnn->Status = "Available";

        pnn->pNext = NULL;

        attachProperty(pnn);
        savePropertyToFile();

        cout << "Property added successfully. New ID = " << pnn->property_Id << endl;

    }

    void deleteProperty()
    {
        int propertyId;


        cout << "Enter property ID to delete: ";
        cin >> propertyId;

        Property* pTrav = propertyPHead;
        Property* pB = NULL;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                if (pB == NULL)
                {
                    propertyPHead = propertyPHead->pNext;
                }
                else if (pTrav != propertyPTail)
                {
                    pB->pNext = pTrav->pNext;
                }
                else
                {
                    pB->pNext = NULL;
                    propertyPTail = pB;
                }
                pTrav->pNext = NULL;
                delete pTrav;
                savePropertyToFile();

                cout << "Property deleted successfully." << endl;
                return;

            }
            pB = pTrav;
            pTrav = pTrav->pNext;
        }

        cout << "Property not found." << endl;
    }
    void deletePropertiesByOwner(int ownerId)
    {
        Property* pTrav = propertyPHead;
        Property* pB = NULL;
        int deletedCount = 0;

        while (pTrav != NULL)
        {
            if (pTrav->owner_Id == ownerId)
            {
                Property* pDelete = pTrav;

                if (pB == NULL)
                {
                    propertyPHead = propertyPHead->pNext;
                    pTrav = propertyPHead;

                    if (propertyPHead == NULL)
                    {
                        propertyPTail = NULL;
                    }
                }
                else
                {
                    pB->pNext = pTrav->pNext;
                    pTrav = pTrav->pNext;

                    if (pDelete == propertyPTail)
                    {
                        propertyPTail = pB;
                    }
                }

                delete pDelete;
                deletedCount++;
            }
            else
            {
                pB = pTrav;
                pTrav = pTrav->pNext;
            }
        }

        savePropertyToFile();

        cout << deletedCount << " properties deleted for this owner." << endl;
    }
    void updateProperty()
    {
        int propertyId;

        cout << "Enter Property ID to update: ";
        cin >> propertyId;

        Property* pTrav = propertyPHead;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                break;
            }

            pTrav = pTrav->pNext;
        }

        if (pTrav == NULL)
        {
            cout << "Property ID not found." << endl;
            return;
        }

        int editLocation;
        cout << "Do you want to edit location? 1 = Yes, 0 = No: ";
        cin >> editLocation;

        if (editLocation == 1)
        {
            cout << "Enter new location: ";
            cin >> pTrav->Location;
        }

        int editType;
        cout << "Do you want to edit type? 1 = Yes, 0 = No: ";
        cin >> editType;

        if (editType == 1)
        {
            cout << "Enter new type (Apartment / Villa / Shop): ";
            cin >> pTrav->Type;
        }

        int editPrice;
        cout << "Do you want to edit price? 1 = Yes, 0 = No: ";
        cin >> editPrice;

        if (editPrice == 1)
        {
            cout << "Enter new price: ";
            cin >> pTrav->Price;
        }

        int editStatus;
        cout << "Do you want to edit status? 1 = Yes, 0 = No: ";
        cin >> editStatus;

        if (editStatus == 1)
        {
            cout << "Enter new status (Available / Sold / Rented): ";
            cin >> pTrav->Status;
        }

        int editOwnerId;
        cout << "Do you want to edit owner ID? 1 = Yes, 0 = No: ";
        cin >> editOwnerId;

        if (editOwnerId == 1)
        {
            cout << "Enter new owner ID: ";
            cin >> pTrav->owner_Id;
        }

        savePropertyToFile();

        cout << "Property updated successfully." << endl;
    }





};

// ============== sales Node =============
class Sale
{
public:
    int sale_Id;
    int property_Id;
    int buyer_Id;
    float price;
    int date[3];

    Sale* pNext;
};

class SaleList
{
public:
    Sale* salePHead;
    Sale* salePTail;
    SaleList()
    {
        salePHead = NULL;
        salePTail = NULL;
    }

    void attachSale(Sale* pnn)
    {
        pnn->pNext = NULL;

        if (salePHead == NULL)
        {
            salePHead = pnn;
            salePTail = pnn;
        }
        else
        {
            salePTail->pNext = pnn;
            salePTail = pnn;
        }
    }

    void displaySales()
    {
        Sale* pTrav = salePHead;

        while (pTrav != NULL)
        {

            cout << "Sale ID: " << pTrav->sale_Id << ",";
            cout << " Property ID: " << pTrav->property_Id << ",";
            cout << " Buyer ID: " << pTrav->buyer_Id << ",";
            cout << " Price: " << pTrav->price << ",";
            cout << " Date: " << pTrav->date[0] << "/";
            cout << " Date: " << pTrav->date[1] << "/";
            cout << " Date: " << pTrav->date[2] << endl;

            pTrav = pTrav->pNext;
        }
    }
    void displaySalesByPropertyId(int propertyId)
    {
        Sale* pTrav = salePHead;
        int found = 0;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                found = 1;

                cout << "Sale ID: " << pTrav->sale_Id << ",";
                cout << " Property ID: " << pTrav->property_Id << ",";
                cout << " Buyer ID: " << pTrav->buyer_Id << ",";
                cout << " Price: " << pTrav->price << ",";
                cout << " Date: " << pTrav->date[0] << "/";
                cout << " Date: " << pTrav->date[1] << "/";
                cout << " Date: " << pTrav->date[2] << endl;
            }

            pTrav = pTrav->pNext;
        }

        if (found == 0)
        {
            cout << "No sales found for this property." << endl;
        }
    }

    ~SaleList()
    {
        Sale* pTrav = salePHead;

        while (salePHead != NULL)
        {
            salePHead = salePHead->pNext;
            delete pTrav;
            pTrav = salePHead;
        }
    }

    // Read users from file and store them in linked list
    void readSalesFromFile()
    {

        ifstream file;
        file.open("sales.txt");

        if (!file.is_open())
        {
            cout << "File not found!" << endl;
            return;
        }

        string line;
        int lineNumber = 0;

        while (getline(file, line))
        {
            // Skip first line because it is the header
            if (lineNumber == 0)
            {
                lineNumber++;
                continue;
            }

            string temp[5][3] = {};
            int k = 0;

            // Split line by comma
            int ct = 0;
            for (size_t i = 0; i < line.length(); i++)
            {
                if (line[i] == ',')
                {
                    k++;

                }
                else if (line[i] == '/' && k == 4)
                {
                    ct++;
                }
                else
                {
                    temp[k][ct] += line[i];
                }
            }

            // Create new node
            Sale* pnn = new Sale;

            pnn->sale_Id = stoi(temp[0][0]);
            pnn->property_Id = stoi(temp[1][0]);
            pnn->buyer_Id = stoi(temp[2][0]);
            pnn->price = stof(temp[3][0]);
            for (int i = 0; i < 3; i++)
            {
                pnn->date[i] = stoi(temp[4][i]);
            }

            // Attach node to linked list
            attachSale(pnn);

            lineNumber++;
        }

        file.close();
    }

    void saveSalesToFile()
    {
        ofstream file;
        file.open("sales.txt");

        if (!file.is_open())
        {
            cout << "Cannot open sales file for writing!" << endl;
            return;
        }

        file << "SALE_ID,PROPERTY_ID,BUYER_ID,PRICE,DATE" << endl;

        Sale* pTrav = salePHead;

        while (pTrav != NULL)
        {

            file << pTrav->sale_Id << ",";
            file << pTrav->property_Id << ",";
            file << pTrav->buyer_Id << ",";
            file << pTrav->price << ",";
            file << pTrav->date[0] << "/";
            file << pTrav->date[1] << "/";
            file << pTrav->date[2] << endl;

            pTrav = pTrav->pNext;
        }

        file.close();
    }

    int getNextSaleId()
    {
        if (salePHead == NULL)
        {
            return 1;
        }

        return salePTail->sale_Id + 1;
    }

    void buyProperty(PropertyList& properties, User* currentUser)
    {

        cout << "\n===== Available Properties =====" << endl;
        int foundAvailable = 0;

        Property* pt = properties.propertyPHead;

        while (pt != NULL)
        {
            if (pt->Status == "Available")
            {
                foundAvailable = 1;

                properties.displayOneProperty(pt);
            }
            pt = pt->pNext;
        }

        if (!foundAvailable)
        {
            cout << "No available properties to buy." << endl;
            return;
        }



        int propertyId;

        cout << "\nEnter Property ID to buy: ";
        cin >> propertyId;

        Property* selectedProperty = properties.findPropertyById(propertyId);

        if (selectedProperty == NULL)
        {
            cout << "Property not found." << endl;
            return;
        }

        if (selectedProperty->owner_Id == currentUser->id)
        {
            cout << "You cannot buy your own property." << endl;
            return;
        }

        if (selectedProperty->Status != "Available")
        {
            cout << "This property is not available." << endl;
            return;

        }
        Sale* pnn = new Sale;

        pnn->sale_Id = getNextSaleId();
        pnn->property_Id = selectedProperty->property_Id;
        pnn->buyer_Id = currentUser->id;
        pnn->price = selectedProperty->Price;

        cout << "Enter sale day: ";
        cin >> pnn->date[0];

        cout << "Enter sale month: ";
        cin >> pnn->date[1];

        cout << "Enter sale year: ";
        cin >> pnn->date[2];


        attachSale(pnn);

        selectedProperty->Status = "Sold";
        selectedProperty->owner_Id = currentUser->id;

        saveSalesToFile();
        properties.savePropertyToFile();

        cout << "Property bought successfully." << endl;
        cout << "Sale ID: " << pnn->sale_Id << endl;


    }


    void displaySalesByBuyer(User* current)
    {
        Sale* pt = salePHead;
        int found = 0;

        cout << "\n===== My Purchases =====" << endl;

        while (pt != NULL)
        {
            if (current->id == pt->buyer_Id)
            {
                found = 1;

                cout << "Sale ID: " << pt->sale_Id;
                cout << " Property ID: " << pt->property_Id;
                cout << " Buyer ID: " << pt->buyer_Id;
                cout << " Price: " << pt->price;
                cout << " Sale Date: ";
                cout << pt->date[0] << "/";
                cout << pt->date[1] << "/";
                cout << pt->date[2] << endl;
            }

            pt = pt->pNext;
        }

        if (found == 0)
        {
            cout << "No purchases found for this user." << endl;
        }
    }

    void deleteSalesByPropertyId(int propertyId)
    {
        Sale* pTrav = salePHead;
        Sale* pB = NULL;
        int deletedCount = 0;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                Sale* pDelete = pTrav;

                if (pB == NULL)
                {
                    salePHead = salePHead->pNext;
                    pTrav = salePHead;

                    if (salePHead == NULL)
                    {
                        salePTail = NULL;
                    }
                }
                else
                {
                    pB->pNext = pTrav->pNext;
                    pTrav = pTrav->pNext;

                    if (pDelete == salePTail)
                    {
                        salePTail = pB;
                    }
                }

                delete pDelete;
                deletedCount++;
            }
            else
            {
                pB = pTrav;
                pTrav = pTrav->pNext;
            }
        }

        saveSalesToFile();

        if (deletedCount > 0)
        {
            cout << deletedCount << " sales deleted for property ID " << propertyId << "." << endl;
        }
    }
};

// ============== Rental Node =============

class Rental
{
public:
    int rental_Id;
    int property_Id;
    string tenant_Name;
    float rent_Price;
    int duration;
    int date[3];

    Rental* pNext;
};

// ============== Rental Linked List =============

class RentalList
{
public:
    Rental* rentalPHead;
    Rental* rentalPTail;

    RentalList()
    {
        rentalPHead = NULL;
        rentalPTail = NULL;
    }

    void attachRental(Rental* pnn)
    {
        pnn->pNext = NULL;

        if (rentalPHead == NULL)
        {
            rentalPHead = pnn;
            rentalPTail = pnn;
        }
        else
        {
            rentalPTail->pNext = pnn;
            rentalPTail = pnn;
        }
    }

    void displayRentals()
    {
        Rental* pTrav = rentalPHead;

        while (pTrav != NULL)
        {
            cout << "Rental ID: " << pTrav->rental_Id << ",";
            cout << " Property ID: " << pTrav->property_Id << ",";
            cout << " Tenant Name: " << pTrav->tenant_Name << ",";
            cout << " Rent Price: " << pTrav->rent_Price << ",";
            cout << " Duration: " << pTrav->duration << ",";
            cout << " Date: ";
            cout << pTrav->date[0] << "/";
            cout << pTrav->date[1] << "/";
            cout << pTrav->date[2] << endl;

            pTrav = pTrav->pNext;
        }
    }

    void readRentalsFromFile()
    {
        ifstream file;
        file.open("rentals.txt");

        if (!file.is_open())
        {
            cout << "Rentals file not found!" << endl;
            return;
        }

        string line;
        int lineNumber = 0;

        while (getline(file, line))
        {
            if (lineNumber == 0)
            {
                lineNumber++;
                continue;
            }

            if (line == "")
            {
                continue;
            }

            string temp[6][3] = {};
            int k = 0;
            int ct = 0;

            for (size_t i = 0; i < line.length(); i++)
            {
                if (line[i] == ',')
                {
                    k++;
                    ct = 0;
                }
                else if (line[i] == '/' && k == 5)
                {
                    ct++;
                }
                else
                {
                    temp[k][ct] += line[i];
                }
            }

            Rental* pnn = new Rental;

            pnn->rental_Id = stoi(temp[0][0]);
            pnn->property_Id = stoi(temp[1][0]);
            pnn->tenant_Name = temp[2][0];
            pnn->rent_Price = stof(temp[3][0]);
            pnn->duration = stoi(temp[4][0]);

            for (int i = 0; i < 3; i++)
            {
                pnn->date[i] = stoi(temp[5][i]);
            }

            pnn->pNext = NULL;

            attachRental(pnn);

            lineNumber++;
        }

        file.close();
    }

    void saveRentalsToFile()
    {
        ofstream file;
        file.open("rentals.txt");

        if (!file.is_open())
        {
            cout << "Cannot open rentals file for writing!" << endl;
            return;
        }

        file << "RENTAL_ID,PROPERTY_ID,TENANT_NAME,RENT_PRICE,DURATION,DATE" << endl;

        Rental* pTrav = rentalPHead;

        while (pTrav != NULL)
        {
            file << pTrav->rental_Id << ",";
            file << pTrav->property_Id << ",";
            file << pTrav->tenant_Name << ",";
            file << pTrav->rent_Price << ",";
            file << pTrav->duration << ",";
            file << pTrav->date[0] << "/";
            file << pTrav->date[1] << "/";
            file << pTrav->date[2] << endl;

            pTrav = pTrav->pNext;
        }

        file.close();
    }

    int getNextRentalId()
    {
        if (rentalPHead == NULL)
        {
            return 1;
        }

        return rentalPTail->rental_Id + 1;
    }
    int dateToDays(int day, int month, int year)
    {
        return day + month * 30 + year * 360;
    }
    int isValidDate(int day, int month, int year)
    {
        if (year <= 0)
        {
            return 0;
        }

        if (month <= 0 || month > 12)
        {
            return 0;
        }

        if (day <= 0 || day > 30)
        {
            return 0;
        }

        return 1;
    }

    int isPropertyAForRent(int propertyId, int day, int month, int year, int duration)
    {
        int newStart = dateToDays(day, month, year);
        int newEnd = newStart + duration;

        Rental* pt = rentalPHead;
        while (pt != NULL)
        {
            if (pt->property_Id == propertyId)
            {
                int oldStart = dateToDays(pt->date[0], pt->date[1], pt->date[2]);
                int oldEnd = oldStart + pt->duration;

                if (newStart <= oldEnd && newEnd >= oldStart)
                {
                    return 0;
                }
            }
            pt = pt->pNext;
        }

        return 1;
    }
    void rentProperty(PropertyList& properties, User* currentUser)
    {

        Property* pt = properties.propertyPHead;
        int foundAvailable = 0;

        while (pt != NULL)
        {
            if (pt->Status != "Sold")
            {
                foundAvailable = 1;
                properties.displayOneProperty(pt);
            }

            pt = pt->pNext;
        }

        if (foundAvailable == 0)
        {
            cout << "No available properties to rent." << endl;
            return;
        }

        int propertyId;

        cout << "\nEnter Property ID to rent: ";
        cin >> propertyId;

        Property* selectedProperty = properties.findPropertyById(propertyId);

        if (selectedProperty->owner_Id == currentUser->id)
        {
            cout << "You cannot rent your own property." << endl;
            return;
        }
        if (selectedProperty == NULL)
        {
            cout << "Property not found." << endl;
            return;
        }

        if (selectedProperty->Status == "Sold")
        {
            cout << "This property is not available or Rented." << endl;
            return;
        }


        int duration;
        int day;
        int month;
        int year;

        cout << "Enter rental duration in days: ";
        cin >> duration;

        cout << "Enter rental day: ";
        cin >> day;

        cout << "Enter rental month: ";
        cin >> month;

        cout << "Enter rental year: ";
        cin >> year;

        if (!isValidDate(day, month, year))
        {
            cout << "Invalid date. Month must be from 1 to 12 and day must be from 1 to 30." << endl;
            return;
        }

        Rental* pnn = new Rental;


        if (selectedProperty->Status == "Rented")
        {

            if (!isPropertyAForRent(propertyId, day, month, year, duration))
            {
                cout << "This property is already rented in this date range." << endl;
                return;
            }
        }

        pnn->rental_Id = getNextRentalId();
        pnn->property_Id = selectedProperty->property_Id;
        pnn->tenant_Name = currentUser->name;
        pnn->rent_Price = selectedProperty->Price;

        pnn->date[0] = day;
        pnn->date[1] = month;
        pnn->date[2] = year;
        pnn->duration = duration;

        pnn->pNext = NULL;

        attachRental(pnn);

        selectedProperty->Status = "Rented";
        saveRentalsToFile();
        properties.savePropertyToFile();

        cout << "Property rented successfully." << endl;
        cout << "Rental ID: " << pnn->rental_Id << endl;
    }


    void displayRentalsByPropertyId(int propertyId)
    {
        Rental* pTrav = rentalPHead;
        int found = 0;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                found = 1;

                cout << "Rental ID: " << pTrav->rental_Id << ",";
                cout << " Property ID: " << pTrav->property_Id << ",";
                cout << " Tenant Name: " << pTrav->tenant_Name << ",";
                cout << " Rent Price: " << pTrav->rent_Price << ",";
                cout << " Duration: " << pTrav->duration << ",";
                cout << " Date: ";
                cout << pTrav->date[0] << "/";
                cout << pTrav->date[1] << "/";
                cout << pTrav->date[2] << endl;
            }

            pTrav = pTrav->pNext;
        }

        if (found == 0)
        {
            cout << "No rentals found for this property." << endl;
        }
    }

    void displayRentalsByOwner(User* current, PropertyList& properties)
    {
        cout << "\n===== Rentals For My Properties =====" << endl;

        Rental* pt = rentalPHead;
        int flag = 0;
        while (pt != NULL)
        {
            Property* ch = properties.findPropertyById(pt->property_Id);

            if (ch != NULL && ch->owner_Id == current->id)
            {
                flag = 1;
                cout << "Rental ID: " << pt->rental_Id;
                cout << " Property ID: " << pt->property_Id;
                cout << " Tenant Name: " << pt->tenant_Name;
                cout << " Rent Price: " << pt->rent_Price;
                cout << " Duration: " << pt->duration << " days";
                cout << " Date: ";
                cout << pt->date[0] << "/";
                cout << pt->date[1] << "/";
                cout << pt->date[2] << endl;
            }
            pt = pt->pNext;
        }
        if (!flag)
        {
            cout << "No rentals found for your properties." << endl;
        }
    }

    void deleteRentalsByPropertyId(int propertyId)
    {
        Rental* pTrav = rentalPHead;
        Rental* pB = NULL;
        int deletedCount = 0;

        while (pTrav != NULL)
        {
            if (pTrav->property_Id == propertyId)
            {
                Rental* pDelete = pTrav;

                if (pB == NULL)
                {
                    rentalPHead = rentalPHead->pNext;
                    pTrav = rentalPHead;

                    if (rentalPHead == NULL)
                    {
                        rentalPTail = NULL;
                    }
                }
                else
                {
                    pB->pNext = pTrav->pNext;
                    pTrav = pTrav->pNext;

                    if (pDelete == rentalPTail)
                    {
                        rentalPTail = pB;
                    }
                }

                delete pDelete;
                deletedCount++;
            }
            else
            {
                pB = pTrav;
                pTrav = pTrav->pNext;
            }
        }

        saveRentalsToFile();

        if (deletedCount > 0)
        {
            cout << deletedCount << " rentals deleted for property ID " << propertyId << "." << endl;
        }
    }
    ~RentalList()
    {
        Rental* pTrav = rentalPHead;

        while (rentalPHead != NULL)
        {
            rentalPHead = rentalPHead->pNext;
            delete pTrav;
            pTrav = rentalPHead;
        }
    }
};


void deleteOwnerFull(UserList& users, PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int ownerId;

    cout << "Enter owner ID to delete: ";
    cin >> ownerId;

    User* owner = users.findUserById(ownerId);

    if (owner == NULL)
    {
        cout << "Owner not found." << endl;
        return;
    }

    if (owner->userType != 1)
    {
        cout << "This user is not an owner." << endl;
        return;
    }

    Property* pTrav = properties.propertyPHead;

    while (pTrav != NULL)
    {
        if (pTrav->owner_Id == ownerId)
        {


            sales.deleteSalesByPropertyId(pTrav->property_Id);
            rentals.deleteRentalsByPropertyId(pTrav->property_Id);
        }

        pTrav = pTrav->pNext;
    }

    properties.deletePropertiesByOwner(ownerId);

    users.deleteOwner(ownerId);

    cout << "Full owner deletion completed." << endl;
}

void deletePropertyFull(PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int propertyId;

    cout << "Enter property ID to delete: ";
    cin >> propertyId;

    Property* pTrav = properties.propertyPHead;
    Property* pB = NULL;

    while (pTrav != NULL)
    {
        if (pTrav->property_Id == propertyId)
        {
            // First delete related sales and rentals
            sales.deleteSalesByPropertyId(propertyId);
            rentals.deleteRentalsByPropertyId(propertyId);

            // Now delete the property itself
            if (pB == NULL)
            {
                properties.propertyPHead = properties.propertyPHead->pNext;

                if (properties.propertyPHead == NULL)
                {
                    properties.propertyPTail = NULL;
                }
            }
            else
            {
                pB->pNext = pTrav->pNext;

                if (pTrav == properties.propertyPTail)
                {
                    properties.propertyPTail = pB;
                }
            }

            pTrav->pNext = NULL;
            delete pTrav;

            properties.savePropertyToFile();

            cout << "Property and related sales/rentals deleted successfully." << endl;
            return;
        }

        pB = pTrav;
        pTrav = pTrav->pNext;
    }

    cout << "Property not found." << endl;
}

void manageOwners(UserList& users, PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int action = 0;

    while (action != 5)
    {
        cout << "\n===== Manage Owners =====" << endl;
        cout << "1. View Owners" << endl;
        cout << "2. Update Owner" << endl;
        cout << "3. Delete Owner" << endl;
        cout << "4. View All Users" << endl;
        cout << "5. Back" << endl;

        cout << "Enter action: ";
        cin >> action;

        if (action == 1)
        {
            users.displayOwners();
        }
        else if (action == 2)
        {
            users.updateOwner();
        }
        else if (action == 3)
        {
            deleteOwnerFull(users, properties, sales, rentals);
        }
        else if (action == 4)
        {
            users.displayUsers();
        }
        else if (action == 5)
        {
            cout << "Back to admin menu." << endl;
        }
        else
        {
            cout << "Invalid action!" << endl;
        }
    }
}
void manageProperties(UserList& users, PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    (void)users;
    int action = 0;

    while (action != 5)
    {
        cout << "\n===== Manage Properties =====" << endl;
        cout << "1. Add Property" << endl;
        cout << "2. Update Property" << endl;
        cout << "3. Delete Property" << endl;
        cout << "4. View Properties" << endl;
        cout << "5. Back" << endl;

        cout << "Enter action: ";
        cin >> action;

        if (action == 1)
        {
            properties.addProperty();
        }
        else if (action == 2)
        {
            properties.updateProperty();
        }
        else if (action == 3)
        {
            deletePropertyFull(properties, sales, rentals);
        }
        else if (action == 4)
        {
            properties.displayProperties();
        }
        else if (action == 5)
        {
            cout << "Back to admin menu." << endl;
        }
        else
        {
            cout << "Invalid action!" << endl;
        }
    }
}

void propertyReport(PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int propertyId;
    cout << "\n===== Property Report =====" << endl;
    cout << "Enter Property ID: ";
    cin >> propertyId;

    Property* pt = properties.findPropertyById(propertyId);

    if (pt == NULL)
    {
        cout << "Property not found." << endl;
        return;
    }
    cout << "\n----- Property Details -----" << endl;
    properties.displayOneProperty(pt);

    cout << "\n----- Sales History -----" << endl;
    sales.displaySalesByPropertyId(propertyId);

    cout << "\n----- Rental History -----" << endl;
    rentals.displayRentalsByPropertyId(propertyId);

    cout << "\n===== End of Report =====" << endl;
}


int dateToDaysForStatistics(int day, int month, int year)
{
    return day + (month - 1) * 30 + year * 360;
}

int isValidDateForStatistics(int day, int month, int year)
{
    if (year <= 0)
    {
        return 0;
    }

    if (month < 1 || month > 12)
    {
        return 0;
    }

    if (day < 1 || day > 30)
    {
        return 0;
    }

    return 1;
}

void showStatistics(SaleList& sales, RentalList& rentals)
{
    int startDay, startMonth, startYear;
    int endDay, endMonth, endYear;

    cout << "\n===== Statistics By Date Range =====" << endl;

    cout << "Enter start day: ";
    cin >> startDay;

    cout << "Enter start month: ";
    cin >> startMonth;

    cout << "Enter start year: ";
    cin >> startYear;

    cout << "Enter end day: ";
    cin >> endDay;

    cout << "Enter end month: ";
    cin >> endMonth;

    cout << "Enter end year: ";
    cin >> endYear;

    if (!isValidDateForStatistics(startDay, startMonth, startYear))
    {
        cout << "Invalid start date. Day must be 1-30 and month must be 1-12." << endl;
        return;
    }

    if (!isValidDateForStatistics(endDay, endMonth, endYear))
    {
        cout << "Invalid end date. Day must be 1-30 and month must be 1-12." << endl;
        return;
    }

    int startDate = dateToDaysForStatistics(startDay, startMonth, startYear);
    int endDate = dateToDaysForStatistics(endDay, endMonth, endYear);

    if (startDate > endDate)
    {
        cout << "Invalid range. Start date cannot be after end date." << endl;
        return;
    }

    int totalSales = 0;
    float totalSalesPrice = 0;
    float salesRevenue = 0;

    Sale* saleTrav = sales.salePHead;

    while (saleTrav != NULL)
    {
        int saleDate = dateToDaysForStatistics(
            saleTrav->date[0],
            saleTrav->date[1],
            saleTrav->date[2]
        );

        if (saleDate >= startDate && saleDate <= endDate)
        {
            totalSales++;
            totalSalesPrice += saleTrav->price;
            salesRevenue += saleTrav->price * 0.30;
        }

        saleTrav = saleTrav->pNext;
    }

    int totalRentals = 0;
    float totalRentalPrice = 0;
    float rentalRevenue = 0;

    Rental* rentalTrav = rentals.rentalPHead;

    while (rentalTrav != NULL)
    {
        int rentalStart = dateToDaysForStatistics(
            rentalTrav->date[0],
            rentalTrav->date[1],
            rentalTrav->date[2]
        );

        int rentalEnd = rentalStart + rentalTrav->duration - 1;

        if (rentalStart <= endDate && rentalEnd >= startDate)
        {
            totalRentals++;
            totalRentalPrice += rentalTrav->rent_Price;
            rentalRevenue += rentalTrav->rent_Price * 0.10;
        }

        rentalTrav = rentalTrav->pNext;
    }

    cout << "\n===== Statistics Result =====" << endl;

    cout << "Selected Date Range: ";
    cout << startDay << "/" << startMonth << "/" << startYear;
    cout << " to ";
    cout << endDay << "/" << endMonth << "/" << endYear << endl;

    cout << "\n----- Sales Statistics -----" << endl;
    cout << "Total Sales: " << totalSales << endl;
    cout << "Total Sales Prices: " << totalSalesPrice << endl;
    cout << "Sales Revenue 30%: " << salesRevenue << endl;

    cout << "\n----- Rental Statistics -----" << endl;
    cout << "Total Rentals: " << totalRentals << endl;
    cout << "Total Rental Prices: " << totalRentalPrice << endl;
    cout << "Rental Revenue 10%: " << rentalRevenue << endl;

    cout << "\n----- Total Revenue -----" << endl;
    cout << "Total Revenue: " << salesRevenue + rentalRevenue << endl;

    cout << "\n===== End of Statistics =====" << endl;
}


void ownerMenu(User*& currentUser, UserList& users, PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int actionOwner = 0;

    while (currentUser != NULL && actionOwner != 6)
    {

        cout << "\n===== Owner Menu =====" << endl;
        cout << "1. Browse Properties" << endl;
        cout << "2. Search Property" << endl;
        cout << "3. Buy Property" << endl;
        cout << "4. Rent Property" << endl;
        cout << "5. View Transactions" << endl;
        cout << "6. Logout" << endl;

        cout << "Enter action: ";
        cin >> actionOwner;

        if (actionOwner == 1)
        {
            properties.browseProperties();
        }
        else if (actionOwner == 2)
        {
            properties.searchProperty(currentUser);
        }
        else if (actionOwner == 3)
        {
            sales.buyProperty(properties, currentUser);
        }
        else if (actionOwner == 4)
        {
            rentals.rentProperty(properties, currentUser);
        }
        else if (actionOwner == 5)
        {
            sales.displaySalesByBuyer(currentUser);
            rentals.displayRentalsByOwner(currentUser, properties);
        }
        else if (actionOwner == 6)
        {
            users.logout(currentUser);
        }
        else
        {
            cout << "Invalid action!" << endl;
        }
    }
}
void adminMenu(User*& currentUser, UserList& users, PropertyList& properties, SaleList& sales, RentalList& rentals)
{
    int actionAdmin = 0;

    while (currentUser != NULL && actionAdmin != 6)
    {
        cout << "\n===== Admin Menu =====" << endl;
        cout << "1. Add User" << endl;
        cout << "2. Manage Properties" << endl;
        cout << "3. Manage Owners" << endl;
        cout << "4. Property Reports" << endl;
        cout << "5. Statistics" << endl;
        cout << "6. Logout" << endl;

        cout << "Enter action: ";
        cin >> actionAdmin;

        if (actionAdmin == 1)
        {
            users.addUser();
        }
        else if (actionAdmin == 2)
        {
            manageProperties(users, properties, sales, rentals);
        }
        else if (actionAdmin == 3)
        {
            manageOwners(users, properties, sales, rentals);
        }
        else if (actionAdmin == 4)
        {
            propertyReport(properties, sales, rentals);
        }
        else if (actionAdmin == 5)
        {
            showStatistics(sales, rentals);
        }
        else if (actionAdmin == 6)
        {
            users.logout(currentUser);
        }
        else
        {
            cout << "Invalid action!" << endl;
        }
    }
}
// ================= Main =================

int main()
{
    UserList users;
    users.readFromFile();

    PropertyList properties;
    properties.readPropertyFromFile();

    SaleList sales;
    sales.readSalesFromFile();

    RentalList rentals;
    rentals.readRentalsFromFile();

    int actionLogin = 0;

    while (actionLogin != 2)
    {
        cout << "1. Login" << endl;
        cout << "2. Exit" << endl;
        cin >> actionLogin;
        while (actionLogin != 1 && actionLogin != 2)
        {
            cout << "Enter action again" << endl;
            cin >> actionLogin;
        }
        if (actionLogin == 1)
        {
            User* currentUser = users.login();
            if (currentUser == NULL)
            {
                cout << "Invalid Login!" << endl;
            }
            else
            {
                cout << "Login successful!" << endl;

                if (currentUser->userType == 1)
                {
                    ownerMenu(currentUser, users, properties, sales, rentals);
                }
                else if (currentUser->userType == 2)
                {
                    adminMenu(currentUser, users, properties, sales, rentals);
                }
            }
        }
        if (actionLogin == 2)
        {
            cout << "Exiting program..." << endl;
        }
    }



    return 0;
}