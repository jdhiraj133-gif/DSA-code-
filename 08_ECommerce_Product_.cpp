
#include <iostream>
#include <string>
using namespace std;

// Product structure
struct Product
{
    int id;
    string name;
    float price;
    int quantity;

    Product* next;
};

// Linked List for Product Catalog
class ProductCatalog
{
private:
    Product* head;

    // Hash Table
    static const int SIZE = 10;
    Product* hashTable[SIZE];

    // Hash Function
    int hashFunction(int id)
    {
        return id % SIZE;
    }

public:

    ProductCatalog()
    {
        head = NULL;

        for (int i = 0; i < SIZE; i++)
            hashTable[i] = NULL;
    }

    // Add New Product
    void addProduct(int id, string name,
                    float price, int quantity)
    {
        if (searchProduct(id) != NULL)
        {
            cout << "Product ID already exists!\n";
            return;
        }

        Product* newProduct = new Product;

        newProduct->id = id;
        newProduct->name = name;
        newProduct->price = price;
        newProduct->quantity = quantity;
        newProduct->next = NULL;

        // Insert into Linked List
        if (head == NULL)
            head = newProduct;
        else
        {
            Product* temp = head;

            while (temp->next != NULL)
                temp = temp->next;

            temp->next = newProduct;
        }

        // Insert into Hash Table using Chaining
        int index = hashFunction(id);

        newProduct->next = hashTable[index];
        hashTable[index] = newProduct;

        cout << "Product added successfully!\n";
    }

    // Search Product using Hash Table
    Product* searchProduct(int id)
    {
        int index = hashFunction(id);

        Product* temp = hashTable[index];

        while (temp != NULL)
        {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    // Display All Products
    void displayProducts()
    {
        if (head == NULL)
        {
            cout << "No products available!\n";
            return;
        }

        cout << "\n--- Product Catalog ---\n";

        Product* temp = head;

        while (temp != NULL)
        {
            cout << "Product ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Price: Rs. " << temp->price << endl;
            cout << "Quantity: " << temp->quantity << endl;
            cout << "----------------------\n";

            temp = temp->next;
        }
    }

    // Update Product
    void updateProduct(int id)
    {
        Product* temp = searchProduct(id);

        if (temp == NULL)
        {
            cout << "Product not found!\n";
            return;
        }

        cout << "Enter new product name: ";
        cin >> ws;
        getline(cin, temp->name);

        cout << "Enter new price: ";
        cin >> temp->price;

        cout << "Enter new quantity: ";
        cin >> temp->quantity;

        cout << "Product updated successfully!\n";
    }

    // Delete Product
    void deleteProduct(int id)
    {
        Product* target = searchProduct(id);

        if (target == NULL)
        {
            cout << "Product not found!\n";
            return;
        }

        // Remove from Linked List
        if (head == target)
            head = head->next;
        else
        {
            Product* temp = head;

            while (temp->next != target)
                temp = temp->next;

            temp->next = target->next;
        }

        // Remove from Hash Table
        int index = hashFunction(id);

        Product* current = hashTable[index];
        Product* previous = NULL;

        while (current != NULL && current != target)
        {
            previous = current;
            current = current->next;
        }

        if (previous == NULL)
            hashTable[index] = current->next;
        else
            previous->next = current->next;

        delete target;

        cout << "Product deleted successfully!\n";
    }
};

// Main Function
int main()
{
    ProductCatalog catalog;

    int choice, id, quantity;
    string name;
    float price;

    do
    {
        cout << "\n===== E-COMMERCE PRODUCT SYSTEM =====\n";
        cout << "1. Add Product\n";
        cout << "2. Display Products\n";
        cout << "3. Search Product\n";
        cout << "4. Update Product\n";
        cout << "5. Delete Product\n";
        cout << "6. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Product ID: ";
                cin >> id;

                cout << "Enter Product Name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter Price: ";
                cin >> price;

                cout << "Enter Quantity: ";
                cin >> quantity;

                catalog.addProduct(id, name, price, quantity);
                break;

            case 2:
                catalog.displayProducts();
                break;

            case 3:
                cout << "Enter Product ID: ";
                cin >> id;

                {
                    Product* p = catalog.searchProduct(id);

                    if (p != NULL)
                    {
                        cout << "Product Found!\n";
                        cout << "Name: " << p->name << endl;
                        cout << "Price: Rs. " << p->price << endl;
                        cout << "Quantity: " << p->quantity << endl;
                    }
                    else
                        cout << "Product not found!\n";
                }
                break;

            case 4:
                cout << "Enter Product ID: ";
                cin >> id;

                catalog.updateProduct(id);
                break;

            case 5:
                cout << "Enter Product ID: ";
                cin >> id;

                catalog.deleteProduct(id);
                break;

            case 6:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
