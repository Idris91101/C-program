#include <stdio.h>
#include <string.h>
#include <conio.h>   /* For clrscr() and getch() in Turbo C */

/* ------------------ GLOBAL DECLARATIONS ------------------- */

int totalSeats = 20;
int busCount = 3;

/* Seat status: 0 = free, 1 = booked */
int seats[3][20];

/* Passenger details */
char names[3][20][50];
char gender[3][20];
int ageArr[3][20];
char mobile[3][20][20];

/* Bus fares */
int busFare[3] = {300, 350, 250}; /* Bus A, B, C */

/* Input & loop variables (global as requested) */
int mainChoice;
int busChoice;
int seatChoice;
int i, j;
char temp[50];
char chChoice;

/* ------------------ FUNCTION DECLARATIONS ------------------- */
void initializeData();
void mainMenu();
void selectBusMenu();
void bookSeat();
void cancelSeat();
void showSeatLayout();
void printSingleTicket(int b, int s);
void printAllTickets();
void ticketChart();
void sortingMenu();
void sortBySeat();
void sortByName();
int calculateFare(int b, int s);

/* ------------------ INITIALIZE ------------------- */
void initializeData()
{
    for(i = 0; i < busCount; i++)
    {
        for(j = 0; j < totalSeats; j++)
        {
            seats[i][j] = 0;
            strcpy(names[i][j], "EMPTY");
            gender[i][j] = '-';
            ageArr[i][j] = 0;
            strcpy(mobile[i][j], "N/A");
        }
    }
}

/* ------------------ MAIN FUNCTION ------------------- */
int main()
{
    initializeData();

    clrscr();
    printf("=== Bus Reservation System (Turbo C) ===\n");
    getch();

    mainMenu();

    getch();   /* wait for a key press before closing */
    return 0;
}

/* ------------------ MAIN MENU ------------------- */
void mainMenu()
{
    while(1)
    {
        clrscr();
        printf("\n================ BUS RESERVATION SYSTEM ================");
        printf("\n1. Select Bus");
        printf("\n2. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &mainChoice);

        if(mainChoice == 1)
        {
            selectBusMenu();
        }
        else if(mainChoice == 2)
        {
            clrscr();
            printf("\nThank you! Exiting program...\n");
            break;
        }
        else
        {
            printf("\nInvalid choice! Press any key to continue...");
            getch();
        }
    }
}

/* ------------------ BUS SELECTION & BUS MENU ------------------- */
void selectBusMenu()
{
    clrscr();
    printf("\n-------------- Select a Bus --------------\n");
    printf("1. Bus A  Mumbai to Pune (Fare: Rs. %d)\n", busFare[0]);
    printf("2. Bus B  Mumbai to Nashik (Fare: Rs. %d)\n", busFare[1]);
    printf("3. Bus C  Pune to Kolhapur (Fare: Rs. %d)\n", busFare[2]);
    printf("Enter bus number (1-3): ");
    scanf("%d", &busChoice);

    if(busChoice < 1 || busChoice > 3)
    {
	printf("\nInvalid Bus! Press any key to return...");
	getch();
	return ;
    }

    while(1)
    {
	clrscr();
	printf("\n------- BUS %d MENU -------\n", busChoice);
	printf("1. Book Seat\n");
	printf("2. Cancel Seat\n");
	printf("3. Show Seat Layout\n");
	printf("4. Print Single Ticket\n");
	printf("5. Print All Booked Tickets\n");
	printf("6. Ticket Chart (Seat -> Name)\n");
	printf("7. Sorting Options\n");
	printf("8. Back to Main Menu\n");
	printf("Enter choice: ");
	scanf("%d", &mainChoice);

	if(mainChoice == 1) bookSeat();
	else if(mainChoice == 2) cancelSeat();
	else if(mainChoice == 3) showSeatLayout();
	else if(mainChoice == 4)
	{
	    printf("\nEnter seat number to print ticket: ");
	    scanf("%d", &seatChoice);
	    if(seatChoice >= 1 && seatChoice <= totalSeats)
	    {
		if(seats[busChoice-1][seatChoice-1] == 1)
		    printSingleTicket(busChoice-1, seatChoice-1);
		else
		{
		    printf("\nSeat not booked! Press any key...");
		    getch();
		}
	    }
	    else
	    {
		printf("\nInvalid seat! Press any key...");
		getch();
	    }
	}
	else if(mainChoice == 5) printAllTickets();
	else if(mainChoice == 6) ticketChart();
	else if(mainChoice == 7) sortingMenu();
	else if(mainChoice == 8) break;
	else
	{
	    printf("\nInvalid option! Press any key...");
	    getch();
	}
    }
}

/* ------------------ BOOK SEAT ------------------- */
void bookSeat()
{
    clrscr();
    showSeatLayout();   /* show current layout */

    printf("\nEnter seat number to book (1-%d): ", totalSeats);
    scanf("%d", &seatChoice);

    if(seatChoice < 1 || seatChoice > totalSeats)
    {
	printf("\nInvalid seat! Press any key...");
	getch();
	return;
    }

    if(seats[busChoice-1][seatChoice-1] == 1)
    {
	printf("\nSeat already booked! Press any key...");
	getch();
	return;
    }

    /* Read passenger details */
    fflush(stdin);
    printf("\nEnter passenger name: ");
    gets(names[busChoice-1][seatChoice-1]);

    printf("Enter age: ");
    scanf("%d", &ageArr[busChoice-1][seatChoice-1]);

    fflush(stdin);
    printf("Enter gender (M/F): ");
    scanf("%c", &gender[busChoice-1][seatChoice-1]);

    fflush(stdin);
    printf("Enter mobile number: ");
    gets(mobile[busChoice-1][seatChoice-1]);

    seats[busChoice-1][seatChoice-1] = 1; /* mark booked */

    printf("\nSeat %d booked successfully! Press any key to view ticket...", seatChoice);
    getch();
    printSingleTicket(busChoice-1, seatChoice-1);
}

/* ------------------ CANCEL SEAT ------------------- */
void cancelSeat()
{
    clrscr();
    showSeatLayout();

    printf("\nEnter seat number to cancel (1-%d): ", totalSeats);
    scanf("%d", &seatChoice);

    if(seatChoice < 1 || seatChoice > totalSeats)
    {
	printf("\nInvalid seat! Press any key...");
	getch();
	return;
    }

    if(seats[busChoice-1][seatChoice-1] == 0)
    {
	printf("\nSeat is already free! Press any key...");
	getch();
	return;
    }

    fflush(stdin);
    printf("Are you sure you want to cancel seat %d? (Y/N): ", seatChoice);
    scanf("%c", &chChoice);

    if(chChoice == 'Y' || chChoice == 'y')
    {
	seats[busChoice-1][seatChoice-1] = 0;
        strcpy(names[busChoice-1][seatChoice-1], "EMPTY");
        gender[busChoice-1][seatChoice-1] = '-';
        ageArr[busChoice-1][seatChoice-1] = 0;
        strcpy(mobile[busChoice-1][seatChoice-1], "N/A");
        printf("\nSeat cancelled! Press any key...");
        getch();
    }
    else
    {
        printf("\nCancellation aborted. Press any key...");
        getch();
    }
}

/* ------------------ SHOW SEAT LAYOUT ------------------- */
void showSeatLayout()
{
    clrscr();
    printf("\n--------- Seat Layout (Bus %d) ---------\n", busChoice);

    for(i = 0; i < totalSeats; i++)
    {
        if(i % 4 == 0) printf("\n");

        if(seats[busChoice-1][i] == 0)
            printf("[%-2d] ", i+1);
        else
            printf("[XX] ");
    }
    printf("\n");
    getch();
}

/* ------------------ PRINT SINGLE TICKET ------------------- */
void printSingleTicket(int b, int s)
{
    int price = calculateFare(b, s);

    clrscr();
    printf("\n----------- BUS TICKET -----------\n");
    printf("Bus           : %c\n", (b==0)?'A':(b==1)?'B':'C');
    printf("Route         : %s\n", (b==0)?"Mumbai -> Pune":(b==1)?"Mumbai -> Nashik":"Pune -> Kolhapur");
    printf("Passenger Name: %s\n", names[b][s]);
    printf("Age           : %d\n", ageArr[b][s]);
    printf("Gender        : %c\n", gender[b][s]);
    printf("Mobile No     : %s\n", mobile[b][s]);
    printf("Seat Number   : %d\n", s+1);
    printf("Fare Paid     : Rs. %d\n", price);
    printf("----------------------------------\n");
    getch();
}

/* ------------------ PRINT ALL BOOKED TICKETS ------------------- */
void printAllTickets()
{
    int any = 0;

    clrscr();
    printf("\n=== All Booked Tickets (Bus %d) ===\n", busChoice);
    for(i = 0; i < totalSeats; i++)
    {
        if(seats[busChoice-1][i] == 1)
        {
            any = 1;
            printSingleTicket(busChoice-1, i);
        }
    }

    if(!any)
    {
        printf("\nNo bookings found for this bus. Press any key...");
        getch();
    }
}

/* ------------------ TICKET CHART (Seat -> Name) ------------------- */
void ticketChart()
{
    clrscr();
    printf("\n--- Ticket Chart (Bus %d) ---\n", busChoice);
    printf("Seat No\t-> Passenger Name\n");
    printf("--------------------------------\n");
    for(i = 0; i < totalSeats; i++)
    {
        if(seats[busChoice-1][i] == 1)
        {
            printf("%-5d -> %s\n", i+1, names[busChoice-1][i]);
        }
    }
    getch();
}

/* ------------------ SORTING MENU ------------------- */
void sortingMenu()
{
    clrscr();
    printf("\n----- Sorting Options -----\n");
    printf("1. Sort by Seat Number (show Seat -> Name)\n");
    printf("2. Sort by Passenger Name (show Name -> Seat)\n");
    printf("Enter choice: ");
    scanf("%d", &mainChoice);

    if(mainChoice == 1) sortBySeat();
    else if(mainChoice == 2) sortByName();
    else
    {
        printf("\nInvalid option! Press any key...");
        getch();
    }
}

/* ------------------ SORT BY SEAT NUMBER ------------------- */
void sortBySeat()
{
    int seatList[20];
    int count = 0;
    int t;

    for(i = 0; i < totalSeats; i++)
    {
        if(seats[busChoice-1][i] == 1)
        {
            seatList[count] = i;
            count++;
        }
    }

    /* simple ascending sort */
    for(i = 0; i < count-1; i++)
    {
        for(j = i+1; j < count; j++)
        {
            if(seatList[i] > seatList[j])
            {
                t = seatList[i];
                seatList[i] = seatList[j];
                seatList[j] = t;
            }
        }
    }

    clrscr();
    printf("\n---- Sorted by Seat Number (Bus %d) ----\n", busChoice);
    for(i = 0; i < count; i++)
    {
        printf("Seat %d -> %s\n", seatList[i] + 1, names[busChoice-1][seatList[i]]);
    }
    getch();
}

/* ------------------ SORT BY NAME ------------------- */
void sortByName()
{
    int seatList[20];
    char nameList[20][50];
    int count = 0;
    int t;
    char tempName[50];

    for(i = 0; i < totalSeats; i++)
    {
        if(seats[busChoice-1][i] == 1)
        {
            seatList[count] = i;
            strcpy(nameList[count], names[busChoice-1][i]);
            count++;
        }
    }

    /* bubble/selection style sort on nameList and maintain seatList mapping */
    for(i = 0; i < count-1; i++)
    {
        for(j = i+1; j < count; j++)
        {
            if(strcmp(nameList[i], nameList[j]) > 0)
            {
                /* swap names */
                strcpy(tempName, nameList[i]);
                strcpy(nameList[i], nameList[j]);
                strcpy(nameList[j], tempName);

                /* swap seats to keep mapping */
                t = seatList[i];
                seatList[i] = seatList[j];
                seatList[j] = t;
            }
        }
    }

    clrscr();
    printf("\n---- Sorted by Name (Bus %d) ----\n", busChoice);
    for(i = 0; i < count; i++)
    {
        printf("%s -> Seat %d\n", nameList[i], seatList[i] + 1);
    }
    getch();
}

/* ------------------ FARE CALCULATION BASED ON AGE ------------------- */
int calculateFare(int b, int s)
{
    int base = busFare[b]; /* base fare for selected bus */
    int a = ageArr[b][s];
    int finalFare = base;

    if(a < 10) finalFare = base - 100;
    else if(a >= 60) finalFare = base - 50;
    /* else between 11 and 59 -> no change */

    if(finalFare < 0) finalFare = 0; /* safeguard */

    return finalFare;
}
