
#include <stdio.h>
#include <string.h>
#define MAX 5

struct Product {
    int code;
    char name[35];
    float price;
    int stock;
};

struct CartItem {
    int code;
    char name[35];
    int qty;
    float total;
};

int main()
{
    struct Product p[MAX] = {
        {101, "Rice", 60, 50},
        {102, "Sugar", 45, 40},
        {103, "Milk", 30, 30},
        {104, "Bread", 40, 25},
        {105, "Oil", 150, 20}
    };

    struct CartItem c[MAX];

    int count = 0;
    int choice, i, j, code, qty, pos;
    float subtotal, discount, tax, total;
    char confirm;

    do
    {
        printf("\nSUPERMARKET BILLING SYSTEM\n");
        printf("1. Display Products\n");
        printf("2. Add Product to Cart\n");
        printf("3. Display Cart\n");
        printf("4. Generate Bill\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nCode\tName\tPrice\tStock\n");

                for(i = 0; i < MAX; i++)
                {
                    printf("%d\t%s\t%.2f\t%d\n",
                    p[i].code, p[i].name,
                    p[i].price, p[i].stock);
                }
                break;

            case 2:
                if(count == MAX)
                {
                    printf("Cart is full!\n");
                }
                else
                {
                    printf("Enter Product ID: ");
                    scanf("%d", &code);

                    pos = -1;

                    for(i = 0; i < MAX; i++)
                    {
                        if(p[i].code == code)
                        {
                            pos = i;
                            break;
                        }
                    }

                    if(pos == -1)
                    {
                        printf("Product not found!\n");
                    }
                    else
                    {
                        printf("Enter Quantity: ");
                        scanf("%d", &qty);

                        if(qty <= 0 || qty > p[pos].stock)
                        {
                            printf("Invalid Quantity!\n");
                        }
                        else
                        {
                            j = 0;

                            while(j < count &&
                            c[j].code != code)
                            {
                                j++;
                            }

                            if(j < count)
                            {
                                if(c[j].qty + qty > p[pos].stock)
                                {
                                    printf("Insufficient Stock!\n");
                                }
                                else
                                {
                                    c[j].qty += qty;
                                    c[j].total =
                                    c[j].qty * p[pos].price;

                                    printf("Product Added!\n");
                                }
                            }
                            else
                            {
                                c[count].code = code;
                                strcpy(c[count].name,
                                p[pos].name);

                                c[count].qty = qty;
                                c[count].total =
                                qty * p[pos].price;

                                count++;

                                printf("Product Added!\n");
                            }
                        }
                    }
                }
                break;

            case 3:
                if(count == 0)
                {
                    printf("Cart is Empty!\n");
                }
                else
                {
                    printf("\nCode\tName\tQty\tTotal\n");

                    for(i = 0; i < count; i++)
                    {
                        printf("%d\t%s\t%d\t%.2f\n",
                        c[i].code, c[i].name,
                        c[i].qty, c[i].total);
                    }
                }
                break;

            case 4:
                if(count == 0)
                {
                    printf("Cart is Empty!\n");
                }
                else
                {
                    subtotal = 0;

                    printf("\nSUPERMARKET RECEIPT\n");
                    printf("Code\tName\tQty\tTotal\n");

                    for(i = 0; i < count; i++)
                    {
                        printf("%d\t%s\t%d\t%.2f\n",
                        c[i].code, c[i].name,
                        c[i].qty, c[i].total);

                        subtotal += c[i].total;
                    }

                    if(subtotal > 1000)
                    {
                        discount = subtotal * 0.10;
                    }
                    else if(subtotal > 500)
                    {
                        discount = subtotal * 0.05;
                    }
                    else
                    {
                        discount = 0;
                    }

                    tax = (subtotal - discount) * 0.05;
                    total = subtotal - discount + tax;

                    printf("\nSubtotal: %.2f", subtotal);
                    printf("\nDiscount: %.2f", discount);
                    printf("\nTax: %.2f", tax);
                    printf("\nFinal Total: %.2f\n", total);

                    printf("Confirm Checkout (Y/N): ");
                    scanf(" %c", &confirm);

                    if(confirm == 'Y' || confirm == 'y')
                    {
                        for(i = 0; i < count; i++)
                        {
                            for(j = 0; j < MAX; j++)
                            {
                                if(c[i].code == p[j].code)
                                {
                                    p[j].stock -= c[i].qty;
                                }
                            }
                        }

                        count = 0;
                        printf("Checkout Successful!\n");
                    }
                    else
                    {
                        printf("Checkout Cancelled!\n");
                    }
                }
                break;

            case 5:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 5);

    return 0;
}

