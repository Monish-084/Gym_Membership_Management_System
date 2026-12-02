#include "gym_management.h"

int main() {
    struct GymSystem gym;
    gym.member_count = 0;
    gym.payment_count = 0;

    load_records(&gym);
    status(&gym);

    int choice;
    do {
        printf("\n=== Gym Membership Management ===\n");
        printf("1. Register New Member\n");
        printf("2. View All Members\n");
        printf("3. Search Member\n");
        printf("4. View Membership Plans\n");
        printf("5. Assign Membership\n");
        printf("6. Record Payment\n");
        printf("7. Renew Membership\n");
        printf("8. Generate Reports\n");
        printf("9. Exit & Save\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                register_member(&gym); 
                break;
            case 2: 
                view_all_members(&gym); 
                break;
            case 3: 
                search_member(&gym); 
                break;
            case 4: 
                display_plans(); 
                break;
            case 5: 
                assign_membership(&gym); 
                break;
            case 6: 
                record_payment(&gym); 
                break;
            case 7: 
                renew_membership(&gym); 
                break;
            case 8: 
                generate_reports(&gym); 
                break;
            case 9:
                save_records(&gym);
                printf("Saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 9);

    return 0;
}