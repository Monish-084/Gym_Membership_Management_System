#include "gym_management.h"
#include<time.h>

int phone_duplicate(struct GymSystem *gym, char *, int);

void date(char *, int);

void status(struct GymSystem *gym);

void register_member(struct GymSystem *gym) {
    // Validate details, auto-increment Member ID, and append to members array
    int duplicate = 0, i = 0;
    int ser_no = gym->member_count;
    char member_name[50], member_age[5], member_gender[5], member_phone[20], member_date[12];

    printf("\nMember ID : %i\n", 1001 + ser_no);
    gym->members[ser_no].member_id = 1001 + ser_no;

    printf("Enter the Member name : ");
    scanf(" %[^\n]", member_name);

    printf("\nEnter The Age : ");
    scanf(" %s", member_age);

    printf("\nEnter the Gender\nEg:(M - Male, F - Female) : ");
    scanf(" %s", member_gender);
    printf("\n");

    do{
        if(duplicate == 2 || duplicate == 3)
        printf("\nEntered Mobile number is Wrong, Re-");
        printf("Enter the Mobile number : ");
        scanf(" %[^\n]", member_phone);
        duplicate = phone_duplicate(gym, member_phone, ser_no);
    }while(duplicate != 1);
    printf("\n");

        printf("Enter the Regestration Date\nEg:(YYYY-MM-DD) : ");
        scanf(" %[^\n]", member_date);
        printf("\n===Registration Completed===\n");

            strcpy(gym->members[ser_no].name, member_name);
            strcpy(gym->members[ser_no].age, member_age);
            strcpy(gym->members[ser_no].gender, member_gender);
            strcpy(gym->members[ser_no].contact, member_phone);
            strcpy(gym->members[ser_no].reg_date, member_date);
            strcpy(gym->members[ser_no].is_active, "In-Active");
            strcpy(gym->members[ser_no].expiry_day, "-");
            gym->members[ser_no].plan_id = 0;
            gym->member_count++;

}

void view_all_members(struct GymSystem *gym) {
    // Iterate over members array and print in tabular format
    printf("\n                                ===GYM-MEMBERS DETAIL===\n");
    printf("-----------------------------------------------------------------------------------------------\n");
    printf("ID    Name            Age   Gender    Ph.no       Reg_Date     Plan ID  Expiry_Date  Status\n");
    printf("-----------------------------------------------------------------------------------------------\n");
    for(int i = 0; i < gym->member_count; i++)
    {
        printf("%-5i %-15s %-7s %-7s %-11s %-12s %-8i %-12s %s\n", gym->members[i].member_id, 
        gym->members[i].name, gym->members[i].age,gym->members[i].gender, gym->members[i].contact, 
        gym->members[i].reg_date,  gym->members[i].plan_id, gym->members[i].expiry_day, 
        gym->members[i].is_active);
    }
    printf("-----------------------------------------------------------------------------------------------\n");
}
void search_member(struct GymSystem *gym) {
    // Search for member by ID and print full profile
    int member_id;
    printf("Enter the Member ID : ");
    scanf(" %i", &member_id);

    int i = member_id - 1001;
    printf("\n                             ===GYM-MEMBERS DETAIL===\n");
    printf("-----------------------------------------------------------------------------------------------\n");
    printf("ID    Name            Age   Gender    Ph.no       Reg_Date     Plan ID  Expiry_Date  Status\n");
    printf("-----------------------------------------------------------------------------------------------\n");

    printf("%-5i %-15s %-7s %-7s %-11s %-12s %-8i %-12s %s\n", gym->members[i].member_id, 
        gym->members[i].name, gym->members[i].age,gym->members[i].gender, gym->members[i].contact, 
        gym->members[i].reg_date,  gym->members[i].plan_id, gym->members[i].expiry_day, 
        gym->members[i].is_active);
    printf("-----------------------------------------------------------------------------------------------\n");
}

void display_plans(void) {
    // Print the 4 predefined membership plans (101-104), durations, and fees
    printf("\n             ====Membership Plans====\n");
    printf("----------------------------------------------------\n");
    printf("Plan ID       Plane Name      Duration       Fee\n");
    printf("----------------------------------------------------\n");
    printf("101           Monthly         30 Days        ₹1,500\n");
    printf("102           Quartely        90 Days        ₹4,000\n");
    printf("103           Half-yearly     180 Days       ₹7,000\n");
    printf("104           Yearly          365 Days       ₹12,000\n");
    printf("----------------------------------------------------\n");
}
void assign_membership(struct GymSystem *gym) {
    // Match member ID, select plan ID, compute expiry date, set active flag
    int member_id, plan_id, plan_days, plan_fee, payment_choice;
    char start_date[15], expiry_date[15], choice, res[5], today_date[15];
    printf("Enter the Member ID : ");
    scanf(" %i", &member_id);

    int i = member_id - 1001, j = gym->payment_count + 2001;

    if(i <= gym->member_count && i >= 0)
    {
        printf("\n                                   ===GYM-MEMBER DETAIL===\n");
        printf("-----------------------------------------------------------------------------------------------\n");
        printf("ID    Name            Age   Gender    Ph.no       Reg_Date     Plan ID  Expiry_Date  Status\n");
        printf("-----------------------------------------------------------------------------------------------\n");
        printf("%-5i %-15s %-7s %-7s %-11s %-12s %-8i %-12s %s\n", gym->members[i].member_id, 
        gym->members[i].name, gym->members[i].age,gym->members[i].gender, gym->members[i].contact, 
        gym->members[i].reg_date,  gym->members[i].plan_id, gym->members[i].expiry_day, 
        gym->members[i].is_active);
        printf("-----------------------------------------------------------------------------------------------\n");
    
        printf("\n===Assign Membership===\n");
        do{
        printf("Enter the Plan ID : ");
        scanf(" %i", &plan_id);
        switch(plan_id)
        {
            case 101:
                    plan_days = 30;
                    plan_fee = 1500;
                    break;
            case 102:
                    plan_days = 90;
                    plan_fee = 4000;
                    break;
            case 103:
                    plan_days = 180;
                    plan_fee = 7000;
                    break;
            case 104:
                    plan_days = 365;
                    plan_fee = 12000;
                    break;
            default:
                    printf("Invalid Plan ID");
                    break;
        }
        }while(plan_id < 100 || plan_id > 105);

        printf("===Payment process===\n");
        printf("1.Cash\n2.UPI\n3.Card\n");
        do{
            printf("Enter the Payment Mode :");
            scanf(" %i", &payment_choice);

            if(payment_choice >= 1 && payment_choice <= 3)
            {
                printf("Total fee : ₹%i\n",plan_fee);
                printf("==('y' or 'Y' if payment is done)==\nNot Done, Enter 'n' or 'N' : ");
                scanf(" %c", &choice);
            }
            if(choice == 'y' || choice == 'Y')
            {
                date(start_date, 0);
                date(expiry_date, plan_days);
                printf("\n\n===Payment complected Successfully===\n\n");
            }
            
        }while(payment_choice < 1 && payment_choice > 3);

        if(choice == 'y' || choice == 'Y')
        { 
            if(payment_choice == 1)
                strcpy(gym->payments[gym->payment_count].payment_mode,"Cash");
            else if(payment_choice == 2)
                strcpy(gym->payments[gym->payment_count].payment_mode,"UPI");
            else
                strcpy(gym->payments[gym->payment_count].payment_mode,"Card");

            if(plan_id == 101)
                strcpy(gym->payments[gym->payment_count].amount,"₹1500");
            else if(plan_id == 102)
                strcpy(gym->payments[gym->payment_count].amount,"₹4000");
            else if(plan_id == 103)
                strcpy(gym->payments[gym->payment_count].amount,"₹7000");
            else
                strcpy(gym->payments[gym->payment_count].amount,"₹12000");

            strcpy(gym->members[i].start_date, start_date);
            strcpy(gym->payments[gym->payment_count].payment_date, start_date);
            strcpy(gym->members[i].expiry_day, expiry_date);
            gym->payments[gym->payment_count].member_id = gym->members[member_id - 1001].member_id;
            gym->members[i].plan_id = plan_id;
            gym->payments[gym->payment_count].plan_id = plan_id;
            gym->payments[gym->payment_count].payment_id = j;
            gym->payment_count++;
        }
        else if(choice == 'n' || choice == 'N'){
            printf("Payment process Failed...\n");
        }
        else{
            printf("Invalid choice, Try again...\n");
        }
        
    }
    else{
        printf("Invalid Member ID\n");
    }
}

void record_payment(struct GymSystem *gym) {

    printf("\n----------------------------------------------------------------------------\n");
    printf("Payment_ID  Member_ID  Plan_ID  Paid_Amount  Payment_Mode  Payment_Date\n");
    printf("----------------------------------------------------------------------------\n");
    for(int i = 0; i < gym->payment_count; i++)
    {
        printf("%-11i %-10i %-8i %-14s %-13s %-10s\n", gym->payments[i].payment_id, 
            gym->payments[i].member_id, gym->payments[i].plan_id, 
            gym->payments[i].amount, gym->payments[i].payment_mode,
            gym->payments[i].payment_date);
    }
    printf("----------------------------------------------------------------------------\n");

}

void renew_membership(struct GymSystem *gym) {
    // Select new plan, extend expiry date, record renewal transaction
    printf("===Renew Membership===\n");
    assign_membership(gym);

    printf("\nMembership renewed successfully!\n");
}

void generate_reports(struct GymSystem *gym) {
    // Sub-menu for active members, expired members, and payment logs
    int choice, flag = 0;
    printf("\n===Generate Reports===\n");
    printf("1. All Members\n2. Active Members\n3. Expired Members\n4. Payment Logs\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice)
    {
        case 1: 
                view_all_members(gym);
                break; 
        case 2:
            printf("\n     ===Active Members===\n");
            printf("-----------------------------------\n");
            printf("Member_ID  Member_Name  Status\n");
            printf("-----------------------------------\n");
            for(int i = 0; i < gym->member_count; i++)
            {
                int res = strcmp(gym->members[i].is_active, "Active");
                if(res == 0)
                printf("%i       %-12s %s\n", i + 1001, gym->members[i].name, gym->members[i].is_active);
            }
            printf("-----------------------------------\n");
            break;
        case 3:
            printf("\n      ===Expired Members===\n");
            printf("-----------------------------------\n");
            printf("Member_ID  Member_Name  Status\n");
            printf("-----------------------------------\n");
            for(int i = 0; i < gym->member_count; i++)
            {
                int res = strcmp(gym->members[i].is_active, "In-Active");
                if(res == 0)
                printf("%i       %-12s %s\n", i + 1001, gym->members[i].name, gym->members[i].is_active);
            }
            printf("-----------------------------------\n");
            break;
        case 4:
            printf("\n      ===Payment Logs===\n");
            printf("-----------------------------------\n");
            printf("Member_ID  Member_Name  Status\n");
            printf("-----------------------------------\n");

            for(int i = 0; i < gym->member_count; i++)
            {
                int res = strcmp(gym->members[i].expiry_day, "-");
                if(res == 0)
                printf("%i       %-12s %s\n", i + 1001, gym->members[i].name, gym->members[i].is_active);
            }
            printf("-----------------------------------\n");
            break;

        default:
            printf("Invalid choice\n");
            break;
            
    }
}

void save_records(struct GymSystem *gym) {
    // Write members and payments to "database.csv"
    FILE *fp = fopen("database.csv", "w");// Open CSV file in write mode

    if(fp == NULL)// File Null check
    {
        printf("Error opening file for saving!\n");
        return;
    }
    for(int i = 0; i < gym->member_count; i++)// Save each contact row as Name,Phone,Email
    {
        fprintf(fp, "%i,%s,%s,%s,%s,%s,%i,%s,%s\n", gym->members[i].member_id, gym->members[i].name, gym->members[i].age,
            gym->members[i].gender, gym->members[i].contact, gym->members[i].reg_date, 
            gym->members[i].plan_id, gym->members[i].expiry_day,  gym->members[i].is_active);
    }

    fclose(fp);// Close the file

    FILE *file = fopen("paymentbase.csv", "w");// Open CSV file in write mode

    if(file == NULL)// File Null check
    {
        printf("Error opening file for saving!\n");
        return;
    }
    for(int i = 0; i < gym->payment_count; i++)
    {
        fprintf(file,"%i,%i,%i,%s,%s,%s\n", gym->payments[i].payment_id, 
            gym->payments[i].member_id, gym->payments[i].plan_id, 
            gym->payments[i].amount, gym->payments[i].payment_mode,
            gym->payments[i].payment_date);
    }

    fclose(file);// Close the file
}

void load_records(struct GymSystem *gym) {
    // Read members and payments from "database.csv"
    FILE *fp = fopen("paymentbase.csv", "r");// Open CSV file in read mode
    int res1 = 6;// Number of tokens successfully read per line
    char today_date[15];

    if(fp == NULL)// Check if file exists
    {
        printf("Database file not found. Starting with empty address book.\n");
        return;
    }

    while(res1 == 6)// Loop while 6 comma-separated tokens are passed as 6
    {
        res1 = fscanf(fp, "%i,%i,%i,%[^,],%[^,],%[^\n]\n", &gym->payments[gym->payment_count].payment_id, 
            &gym->payments[gym->payment_count].member_id, &gym->payments[gym->payment_count].plan_id, 
            gym->payments[gym->payment_count].amount, gym->payments[gym->payment_count].payment_mode,
            gym->payments[gym->payment_count].payment_date);
        gym->payment_count++;// Increment count for each loaded contact
    }
    gym->payment_count--;// Decrement used to set the contact count as correct number
    fclose(fp);

    FILE *file = fopen("database.csv", "r");// Open CSV file in read mode
    int res2 = 9;// Number of tokens successfully read per line

    if(file == NULL)// Check if file exists
    {
        printf("Database file not found. Starting with empty address book.\n");
        return;
    }

    while(res2 == 9)
    {
        res2 = fscanf(file, "%i,%[^,],%[^,],%[^,],%[^,],%[^,],%i,%[^,],%[^\n]\n", &gym->members[gym->member_count].member_id,
                    gym->members[gym->member_count].name, gym->members[gym->member_count].age,
                    gym->members[gym->member_count].gender, gym->members[gym->member_count].contact, 
                    gym->members[gym->member_count].reg_date, &gym->members[gym->member_count].plan_id, 
                    gym->members[gym->member_count].expiry_day, gym->members[gym->member_count].is_active);
        gym->member_count++;// Increment count for each loaded contact

    }
    gym->member_count--;// Decrement used to set the contact count as correct number
    fclose(file);

    date(today_date, 0);
    strcpy(gym->members[0].today_date, today_date);
}

int phone_duplicate(struct GymSystem *gym, char *member_phone, int ser_no)
{
    int count = 0, res = 0, i = 0;
    while(member_phone[i] != '\0')
    {
        count++;
        i++;
    }
    if(ser_no == 0 && count == 10 && member_phone[0] <= '9' && member_phone[0] >= '6')
    {
        return 1;//Valid 
    }
    else if(ser_no != 0 && count == 10 && member_phone[0] <= '9' && member_phone[0] >= '6')
    {
        for(i = 0; i < gym->member_count; i++)
            res = strcmp(gym->members[i].contact, member_phone);

        if(res == 0)
            return 2;
        else
            return 1;
    }
    else
    {
        return 3;
    }
}
void date(char *time_date,int sum)
{
    int rem1 = 0, rem2 = 0, rem3 = 0, count1 = 0, count2 = 0;
    int i = 0;
    time_t raw_time;
    time(&raw_time);
    struct tm *t = localtime(&raw_time);

    t->tm_mday = t->tm_mday + sum;

    mktime(t);

    int day = t->tm_mday;
    int month = t->tm_mon + 1;
    int year = t->tm_year + 1900;
    // printf("%i %i %i", day, month, year);

    while(day != 0 || month != 0 || year != 0)
    {
        if(day != 0)
        {
            rem1 = (rem1 * 10) + (day % 10);
            day = day / 10;
            count1++; 
        }
        if(month != 0)
        {
            rem2 = (rem2 * 10) + (month % 10);
            month = month / 10;
            count2++; 
        }
        if(year != 0)
        {
            rem3 = (rem3 * 10) + (year % 10);
            year = year / 10;
        }
    }

    day = rem1;
    month = rem2;
    year = rem3;

        while(year != 0)
        {
            time_date[i] = year % 10 + '0';
            year = year / 10;
            i++;
        }
        time_date[i] = '-';
        i++;

        if(count2 == 1)
        {
            time_date[i] = '0';
            i++;
        }
        time_date[i] = (month % 10) + '0';
        month = month / 10;
        if(count2 == 2)
        {
            i++;
            time_date[i] = (month % 10) + '0';
            month = month / 10;
        }
        i++;
        time_date[i] = '-';
        i++;

        if(count1 == 1)
        {
            time_date[i] = '0';
            i++;
        }
        time_date[i] = (day % 10) + '0';
        day = day / 10;
        if(count1 == 2)
        {
            i++;
            time_date[i] = (day % 10) + '0';
            day = day / 10;
        }
        i++;
        time_date[i] = '\0';
    
}
void status(struct GymSystem *gym)
{
    for(int i = 0; i < gym->member_count; i++)
    {
        int res = strcmp(gym->members[i].expiry_day, gym->members[0].today_date);

        if(res >= 0)
        {
            strcpy(gym->members[i].is_active, "Active");
        }
        else{
            strcpy(gym->members[i].is_active, "In-Active");
        }
    }
}