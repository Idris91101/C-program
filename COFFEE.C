#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<conio.h>
#include<dos.h>
int main ()
{
int ch,pm,i,am,ins,ret,wb=0;
int success=0;
int price=0;
int token, preptime,transID;
char coffee[20], pt[20];
srand((unsigned) time (NULL));
clrscr ();
  printf("=============================================================\n");
  printf("             Welcome to the Coffee machine\n");
  printf("=============================================================\n");
  printf("Please select your coffee :   \n");
  printf("1. Espresso         - Rs.  80 \n");
  printf("2. Cappuccino       - Rs.  100\n");
  printf("3. Latte            - Rs.  120\n");
  printf("4. Mocha            - Rs.  130\n");
  printf("5. Americano        - Rs.  90\n ");
  printf("=============================================================\n");
  printf("Enter your choice (1-5):");
  scanf("%d", &ch);

switch (ch)
{
 case 1:
  strcpy(coffee, " Espresso");   price = 80;  break;
 case 2:
  strcpy(coffee, " Cappuccino"); price = 100; break;
 case 3:
  strcpy(coffee, "Latte");       price = 120; break;
 case 4:
  strcpy(coffee, "Mocha");       price = 130; break;
 case 5:
  strcpy(coffee, "Americano");   price = 90;  break;
 default :
 printf("\nInvalid choice! Please select between 1 and 5.\n");

}

 printf("\nSelect Payment Mode:\n");
 printf("1. Cash Payment:\n");
 printf("2. Online Payment (UPI/ Card):\n");
 printf("3. Smart Wallet:\n");
 printf("Enter your choice :");
if ((scanf("%d", &pm) !=1);{
printf("Invalid Input\n");

}

switch (pm) {
 case 1:
 strcpy(pt,"Cash");
     printf("Please insert %d:",price);
     scanf("%d",&ins);
if(ins >= price)
{    printf("Payment Successful!");
 if(ins > price)
    printf("Returning change %d\n",ins-price);
}
else
{
     printf("Insufficient amount! Transaction cancelled.\n");
}
break;
case 2:
strcpy(pt,"Online payment");
      printf("\nScan the QR code to pay %d..\n", price);
      printf("processing payment");
for(int i = 0; i < 3; i++);
{     printf("."); delay(700);
}
      printf("\n");
if((rand() % 2) ==0)
{     printf("Paymnet failed! please try again\n");
      printf("Retry? (1 = Yes / 0 = No):");
      scanf("%d",&ret);
if(ret == 1);
{     printf("Reproccesing payment\n");
      delay(1000);
      printf("Payment successful on second attempt! \n");
success=1;
}
else if
{     printf("Transaction cancelled");
   }
}
else
{     printf("Transaction Successful via UPI/Card\n");
success=1;
}
break;
case 3:
  strcpy(pt,"Smart Wallet");
if(wb>=price)
{    printf("\n Smart Wallet balnce before : %d\n", wb);
     wb -= price;
     printf("Payment Successfil! Remaining balance :%d\n", wb);
success=1;
}
 else
{    printf("Insufficient wallet Balance \n");
}
break;
default:
     printf("Invalid payment mode\n");
}
if (success)
{
token=rand()% 9000 + 1000;
preptime= rand() % 6+3;
transID= rand() % 9000+1000;

printf("-------------------------------------------------------------\n");
		     printf("DIGITAL RECEIPT\n");
printf("-------------------------------------------------------------\n");
	 printf("Coffee : %s\n", coffee);
	 printf("Amount Paid :%d\n",price);
	 printf("Payment Mode :%s\n",pt);
	 printf("Transaction ID :TXN%d\n",transID);
	 printf("Token Number :%d\n", token);
	 printf("Preparation Time: %d minutes\n",preptime);
printf("-------------------------------------------------------------\n");
	printf("Your %s is being prepared..\n",coffee);
	printf("Enjoy your freshly brewed coffee!\n");
	}
	printf("\n Thank you for using our smart coffee machine!\n");
	printf("Visit again soon!\n");

getch();
return 0;
}