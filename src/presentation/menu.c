#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "presentation/menu.h"
#include "presentation/display.h"

/* Reads one line safely; returns 0 on EOF. Strips the newline. */
static int readLine(char *buf, size_t size) {
    if (!fgets(buf, (int)size, stdin)) return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    else { int c; while ((c = getchar()) != '\n' && c != EOF) {} } /* discard overflow */
    return 1;
}

/* Returns -1 if the input is not a valid integer. */
static int readInt(const char *prompt) {
    char buf[32], *end;
    printf("%s", prompt);
    if (!readLine(buf, sizeof buf)) return -2; /* EOF */
    long v = strtol(buf, &end, 10);
    if (end == buf || *end != '\0') return -1;
    return (int)v;
}

void displayMenu(void) {
    printf("\n========== Packet Management Menu ==========\n\n");
    printf("1. Receive a new packet\n");
    printf("2. Transmit a packet\n");
    printf("3. Display router state\n");
    printf("0. Quit\n\n");
    printf("=============================================\n");
}

static void handleReceive(Router *r) {
    int priority = readInt("Priority (0 = Normal, 1 = Urgent): ");
    if (priority != 0 && priority != 1) {
        printf("Invalid priority. Packet rejected.\n");
        return;
    }
    char data[PACKET_DATA_SIZE];
    printf("Packet data: ");
    if (!readLine(data, sizeof data)) return;

    Packet p;
    if (receivePacket(r, priority, data, &p)) {
        printf("Packet P%d received (%s).\n", p.id,
               priority ? "pushed onto urgent Stack" : "added to normal Queue");
    } else {
        printf("Error: memory allocation failed.\n");
    }
}

static void handleTransmit(Router *r) {
    Packet p;
    if (transmitPacket(r, &p)) {
        printf("Transmitting ");
        displayPacket(&p);
        printf("\n");
    } else {
        printf("No packet to transmit.\n");
    }
}

void runMenu(Router *r) {
    int choice;
    do {
        displayMenu();
        choice = readInt("Your choice: ");
        switch (choice) {
            case 1:  handleReceive(r);       break;
            case 2:  handleTransmit(r);      break;
            case 3:  displayRouterState(r);  break;
            case 0:
            case -2: printf("Goodbye!\n"); choice = 0; break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);
}
