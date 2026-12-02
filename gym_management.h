#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Member {
    int member_id;
    char name[50];
    char age[5];
    char gender[10];
    char contact[15];
    char reg_date[15];
    int plan_id;
    char today_date[15];
    char start_date[15];
    char expiry_day[15];
    char is_active[10];
};

struct Payment {
    int payment_id;
    int member_id;
    int plan_id;
    char amount[10];
    char payment_date[15];
    char payment_mode[10];
};

struct GymSystem {
    struct Member members[100];
    int member_count;
    struct Payment payments[200];
    int payment_count;
};

void load_records(struct GymSystem *gym);
void save_records(struct GymSystem *gym);
void status(struct GymSystem *gym);
void register_member(struct GymSystem *gym);
void view_all_members(struct GymSystem *gym);
void search_member(struct GymSystem *gym);
void display_plans(void);
void assign_membership(struct GymSystem *gym);
void record_payment(struct GymSystem *gym);
void renew_membership(struct GymSystem *gym);
void generate_reports(struct GymSystem *gym);