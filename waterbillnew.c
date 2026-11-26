#include <stdio.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_CUSTOMERS 200
#define CONSUMER_DETAILS "consumerdetails.txt"
#define PAYMENT_DETAILS "paymentdetails.dat"

struct consumer {
  char name[50];
  char id[5];
  char address[50];
  int zonalcode;
  char phone[11];
  char category;
};

struct payment {
  char consumerid[5];
  float amount;
  char t2[30];
};

struct bill {
  float curr_amount, pre_amount;
  int bill_id;
  float units;
  int t1;
};

/* to know about consumer details */
void consumer_details(int u, struct consumer *c) {
  int i;
  if (u == 0) {
    printf("No consumers registered yet\n");
  }
  for (i = 0; i < u; i++) {
    printf("\n Name:%s\n Address:%s\n Phoneno:%s\n", c[i].name, c[i].address, c[i].phone);
    printf(" Category:%c\n Zonalcode:%d\n Consumerid:%s\n", c[i].category, c[i].zonalcode, c[i].id);
  }
}

/* new registration for consumer */
void newregistration(int *u, struct consumer *c) {
  int per2, i, n, ok, zone;
  char temp[50], cat, per;
  FILE *newconsumer_details;
  printf(" Enter 1 to register new\n Enter 2 to know customer details\n");
  scanf("%d", &per2);
  if (per2 == 1) {
    n = *u;
    printf("NEW CUSTOMER REGISTRATION:\n");
    printf("Enter name of the user:");
    scanf(" %49[^\n]", c[n].name);
    ok = 0;
    while (ok == 0) {
      printf("Enter the phone number of the user:");
      scanf("%49s", temp);
      ok = (strlen(temp) == 10);
      for (i = 0; i < (int)strlen(temp); i++) {
        if (isdigit((unsigned char)temp[i]) == 0) {
          ok = 0;
        }
      }
      if (ok == 0) {
        printf("Enter a \033[31m10 digit phone number\033[0m (numbers only)\n");
      }
    }
    strcpy(c[n].phone, temp);
    ok = 0;
    while (ok == 0) {
      printf("Enter address(eg: Localityname cityname):");
      scanf(" %49[^\n]", c[n].address);
      ok = 1;
      for (i = 0; i < (int)strlen(c[n].address); i++) {
        if (isdigit((unsigned char)c[n].address[i]) != 0) {
          ok = 0;
        }
      }
      if (ok == 0) {
        printf("Please enter localityname and cityname alone, do not enter numbers\n");
      }
    }
    printf("Enter M for Municipality\n");
    printf("Enter C for Corporation\n");
    scanf(" %c", &cat);
    cat = toupper((unsigned char)cat);
    while (cat != 'M' && cat != 'C') {
      printf("Please enter only M or C:");
      scanf(" %c", &cat);
      cat = toupper((unsigned char)cat);
    }
    c[n].category = cat;
    printf(" 00 -Annanagar\n 01 -Arumbakkam\n 02 -Nungambakkam\n 03 -Kodambakkam\n 04 -Thousandlights\n 05 -Parryscorner\n");
    printf("Enter Zonal code:");
    while (scanf("%d", &zone) != 1 || zone < 0 || zone > 5) {
      while (getchar() != '\n');
      printf("Enter a zonal code between 0 and 5:");
    }
    c[n].zonalcode = zone;
    ok = 0;
    while (ok == 0) {
      printf("Enter 4 digit consumer id(Preferabbly first 4 digtis of aadhar):");
      scanf("%49s", temp);
      ok = (strlen(temp) == 4);
      for (i = 0; i < (int)strlen(temp); i++) {
        if (isdigit((unsigned char)temp[i]) == 0) {
          ok = 0;
        }
      }
      for (i = 0; i < n; i++) {
        if (strcmp(c[i].id, temp) == 0) {
          ok = 0;
        }
      }
      if (ok == 0) {
        printf("Enter a valid 4 digit consumer id (First 4 digits of your aadhar )\n");
      }
    }
    strcpy(c[n].id, temp);
    printf("Do you want to save your details (Y/N):");
    scanf(" %c", &per);
    if (per == 'Y' || per == 'y') {
      newconsumer_details = fopen(CONSUMER_DETAILS, "a");
      if (newconsumer_details == NULL) {
        printf("File is not created!!\n");
        return;
      }
      fprintf(newconsumer_details, "Id:%s  Name:%s  Phone:%s  ", c[n].id, c[n].name, c[n].phone);
      fprintf(newconsumer_details, "Category:%c  Zonalcode:%d  Address:%s\n", c[n].category, c[n].zonalcode, c[n].address);
      fclose(newconsumer_details);
      *u = *u + 1;
      printf("File created and details saved successfully\n");
    } else {
      printf("Details not saved\n");
    }
  } else if (per2 == 2) {
    consumer_details(*u, c);
  } else {
    printf("Invalid option\n");
  }
}

/* to know about meter reading and payment */
void payment_tariff(int u, struct consumer *c, struct bill *d) {
  char c_id[50];
  int i, pos;
  float units;
  printf("--------Tariff details-------\n");
  printf("For Municipality:\n First 20 units:INR 5/unit\n From 21 to 50 units=INR 9/unit\n Above 50 units:INR 13/unit\n");
  printf("For Corporation:\n First 20 units:INR 10/unit\n Above 20 units=INR 15/unit\n");
  printf("Enter consumer id:");
  scanf("%49s", c_id);
  pos = -1;
  for (i = 0; i < u; i++) {
    if (strcmp(c_id, c[i].id) == 0) {
      pos = i;
    }
  }
  if (pos == -1) {
    printf("Consumer not found Y_Y\n");
    return;
  }
  printf("CONSUMER FOUND! consumer id:%s\n", c[pos].id);
  printf("Enter the meter readings:");
  while (scanf("%f", &units) != 1 || units < 0) 
  {
    while (getchar() != '\n');
    printf("Please enter a valid number:");
  }
  d[pos].units = units;
  if (c[pos].category == 'M') {
    if (units <= 20.0) {
      d[pos].curr_amount = units * 5.0;
    }  else if (units <= 50.0) {
      d[pos].curr_amount = 20.0 * 5.0 + (units - 20.0) * 9.0;
    }    else {
      d[pos].curr_amount = 20.0 * 5.0 + 30.0 * 9.0 + (units - 50.0) * 13.0;
    }
  }
  else {
    if (units <= 20.0) 
    {
      d[pos].curr_amount = units * 10.0;
    } else
     {
      d[pos].curr_amount = 20.0 * 10.0 + (units - 20.0) * 15.0;
    }
  }
  printf("Your bill amount is: INR %.2f\n", d[pos].curr_amount);
}

/* to pay the bill and store the payment with time stamp */
void billgenerator(int u, struct consumer *c, struct bill *d) {
  char w, c_id[50];
  int i, pos;
  struct payment p;
  time_t now;
  FILE *fp;
  printf("DO YOU WANT TO PAY YOUR CURRENT DUES(Y/N) ?\n");
  scanf(" %c", &w);
  if (w != 'Y' && w != 'y') {
    return;
  }
  printf("Enter your consumer id:");
  scanf("%49s", c_id);
  pos = -1;
  for (i = 0; i < u; i++) {
    if (strcmp(c_id, c[i].id) == 0) {
      pos = i;
    }
  }
  if (pos == -1) {
    printf("Consumer not found Y_Y\n");
    return;
  }
  printf("Customer found!\n");
  if (d[pos].curr_amount <= 0) {
    printf("No dues pending for consumer id:%s\n", c[pos].id);
    return;
  }
  strcpy(p.consumerid, c[pos].id);
  p.amount = d[pos].curr_amount;
  now = time(NULL);
  strftime(p.t2, 30, "%d-%m-%Y %I:%M %p", localtime(&now));
  fp = fopen(PAYMENT_DETAILS, "ab");
  if (fp == NULL) {
    printf("Payment file could not be opened!!\n");
    return;
  }
  fwrite(&p, sizeof(p), 1, fp);
  fclose(fp);
  d[pos].curr_amount = 0;
  printf("DUES PAID SUCCESSFULLY FOR CONSUMER ID:%s\n", c[pos].id);
  printf("Amount: INR %.2f  Paid on: %s\n", p.amount, p.t2);
}

/* to open the .dat file in read mode and show the payment history */
void payment_history() {
  char c_id[50];
  int found;
  float total;
  struct payment p;
  FILE *fp;
  printf("Enter your consumer id:");
  scanf("%49s", c_id);
  fp = fopen(PAYMENT_DETAILS, "rb");
  if (fp == NULL) {
    printf("No payment history available yet\n");
    return;
  }
  found = 0;
  total = 0;
  printf("\n------ PAYMENT HISTORY ------\n");
  printf("Consumer ID   Amount(INR)   Date and Time\n");
  while (fread(&p, sizeof(p), 1, fp) == 1) {
    if (strcmp(p.consumerid, c_id) == 0) {
      printf("%-13s %-13.2f %s\n", p.consumerid, p.amount, p.t2);
      total = total + p.amount;
      found = found + 1;
    }
  }
  fclose(fp);
  if (found == 0) {
    printf("No payments found for this consumer id\n");
  } else {
    printf("Total payments:%d  Total paid: INR %.2f\n", found, total);
  }
}

/* to show the login time */
void lastvisit(char *login_time) {
  printf("Your last login was at: %s\n", login_time);
}

int main() {
  int choice = 0, u = 0;
  char login_time[30];
  time_t now;
  struct consumer c[MAX_CUSTOMERS];
  struct bill d[MAX_CUSTOMERS] = {0};
  now = time(NULL);
  strftime(login_time, 30, "%Y-%m-%d %H:%M:%S", localtime(&now));
  printf("Logged in at: %s\n", login_time);
  while (choice != 6) {
    printf("\n==============Water bill management system============\n");
    printf("               =======MENU=======               \n");
    printf(" 1.New user registration\n");
    printf(" 2.To know about tariff and payment\n 3.To generate bill for payment\n");
    printf(" 4.To check payment history\n 5.To check last visit details\n");
    printf(" 6.To exit\n");
    printf("Enter your choice:");
    if (scanf("%d", &choice) != 1) {
      while (getchar() != '\n');
      choice = 0;
    }
    switch (choice) {
    case 1:
      newregistration(&u, c);
      break;
    case 2:
      payment_tariff(u, c, d);
      break;
    case 3:
      billgenerator(u, c, d);
      break;
    case 4:
      payment_history();
      break;
    case 5:
      lastvisit(login_time);
      break;
    case 6:
      printf("Exiting....\n");
      break;
    default:
      printf("Please enter a number from 1 to 6\n");
    }
  }
  return 0;
}
