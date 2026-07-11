#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    float F[5] = {0};
    float I_savings = 600.0f;
    char B_str[256];
    char fur_names[4][20] = {"MINK", "BEAVER", "ERMINE", "FOX"};
    
    float E1 = 0.0f, B1 = 0.0f, M1 = 0.0f, D1 = 0.0f;
    int J;
    float B_val;
    int P;

    printf("%31sFUR TRADER\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", "");

line_15:
    /* GOSUB 1091 */
    printf("YOU ARE THE LEADER OF A FRENCH FUR TRADING EXPEDITION IN \n");
    printf("1776 LEAVING THE LAKE ONTARIO AREA TO SELL FURS AND GET\n");
    printf("SUPPLIES FOR THE NEXT YEAR.  YOU HAVE A CHOICE OF THREE\n");
    printf("FORTS AT WHICH YOU MAY TRADE.  THE COST OF SUPPLIES\n");
    printf("AND THE AMOUNT YOU RECEIVE FOR YOUR FURS WILL DEPEND\n");
    printf("ON THE FORT THAT YOU CHOOSE.\n");

    I_savings = 600.0f;

line_17:
    printf("DO YOU WISH TO TRADE FURS?\n");

line_18:
    /* GOSUB 1402 */
    printf("ANSWER YES OR NO\n? ");
    scanf("%255s", B_str);
    for (J = 0; B_str[J]; J++) B_str[J] = (char)toupper((unsigned char)B_str[J]);

    if (strcmp(B_str, "YES") == 0) goto line_100;
    /* Basic checked "YES " too but strcmp catches exact matches. */
    goto line_21;

line_21:
    return 0;

line_100:
    printf("\nYOU HAVE $%g SAVINGS.\n", I_savings);
    printf("AND 190 FURS TO BEGIN THE EXPEDITION.\n");

    E1 = floorf((0.15f * gw_rnd() + 0.95f) * 100.0f + 0.5f) / 100.0f;
    B1 = floorf((0.25f * gw_rnd() + 1.00f) * 100.0f + 0.5f) / 100.0f;

    printf("\nYOUR 190 FURS ARE DISTRIBUTED AMONG THE FOLLOWING\n");
    printf("KINDS OF PELTS: MINK, BEAVER, ERMINE AND FOX.\n");

    /* GOSUB 1430 */
    for (J = 1; J <= 4; J++) F[J] = 0;

    for (J = 1; J <= 4; J++) {
        printf("\nHOW MANY %s PELTS DO YOU HAVE? ", fur_names[J - 1]);
        scanf("%f", &F[J]);

        F[0] = F[1] + F[2] + F[3] + F[4];
        if (F[0] == 190.0f) goto line_1100;
        if (F[0] > 190.0f) goto line_500;
    }

    goto line_1100;

line_500:
    printf("\nYOU MAY NOT HAVE THAT MANY FURS.\n");
    printf("DO NOT TRY TO CHEAT.  I CAN ADD.\n");
    printf("YOU MUST START AGAIN.\n");
    goto line_15;

line_508:
    printf("\nDO YOU WANT TO TRADE FURS NEXT YEAR?\n");
    goto line_18;

line_1100:
    printf("YOU MAY TRADE YOUR FURS AT FORT 1, FORT 2,\n");
    printf("OR FORT 3.  FORT 1 IS FORT HOCHELAGA (MONTREAL)\n");
    printf("AND IS UNDER THE PROTECTION OF THE FRENCH ARMY.\n");
    printf("FORT 2 IS FORT STADACONA (QUEBEC) AND IS UNDER THE\n");
    printf("PROTECTION OF THE FRENCH ARMY.  HOWEVER, YOU MUST\n");
    printf("MAKE A PORTAGE AND CROSS THE LACHINE RAPIDS.\n");
    printf("FORT 3 IS FORT NEW YORK AND IS UNDER DUTCH CONTROL.\n");
    printf("YOU MUST CROSS THROUGH IROQUOIS LAND.\n");

line_1110:
    printf("ANSWER 1, 2, OR 3.\n? ");
    scanf("%f", &B_val);

    if (B_val == 1.0f) goto line_1120;
    if (B_val == 2.0f) goto line_1135;
    if (B_val == 3.0f) goto line_1147;
    goto line_1110;

line_1120:
    printf("YOU HAVE CHOSEN THE EASIEST ROUTE.  HOWEVER, THE FORT\n");
    printf("IS FAR FROM ANY SEAPORT.  THE VALUE\n");
    printf("YOU RECEIVE FOR YOUR FURS WILL BE LOW AND THE COST\n");
    printf("OF SUPPLIES HIGHER THAN AT FORTS STADACONA OR NEW YORK.\n");

    /* GOSUB 1400 */
    printf("DO YOU WANT TO TRADE AT ANOTHER FORT?\n");
    printf("ANSWER YES OR NO\n? ");
    scanf("%255s", B_str);
    for (J = 0; B_str[J]; J++) B_str[J] = (char)toupper((unsigned char)B_str[J]);

    if (strcmp(B_str, "YES") == 0) goto line_1110;
    goto line_1160;

line_1135:
    printf("YOU HAVE CHOSEN A HARD ROUTE.  IT IS, IN COMPARSION,\n");
    printf("HARDER THAN THE ROUTE TO HOCHELAGA BUT EASIER THAN\n");
    printf("THE ROUTE TO NEW YORK.  YOU WILL RECEIVE AN AVERAGE VALUE\n");
    printf("FOR YOUR FURS AND THE COST OF YOUR SUPPLIES WILL BE AVERAGE.\n");

    /* GOSUB 1400 */
    printf("DO YOU WANT TO TRADE AT ANOTHER FORT?\n");
    printf("ANSWER YES OR NO\n? ");
    scanf("%255s", B_str);
    for (J = 0; B_str[J]; J++) B_str[J] = (char)toupper((unsigned char)B_str[J]);

    if (strcmp(B_str, "YES") == 0) goto line_1110;
    goto line_1198;

line_1147:
    printf("YOU HAVE CHOSEN THE MOST DIFFICULT ROUTE.  AT\n");
    printf("FORT NEW YORK YOU WILL RECEIVE THE HIGHEST VALUE\n");
    printf("FOR YOUR FURS.  THE COST OF YOUR SUPPLIES\n");
    printf("WILL BE LOWER THAN AT ALL THE OTHER FORTS.\n");

    /* GOSUB 1400 */
    printf("DO YOU WANT TO TRADE AT ANOTHER FORT?\n");
    printf("ANSWER YES OR NO\n? ");
    scanf("%255s", B_str);
    for (J = 0; B_str[J]; J++) B_str[J] = (char)toupper((unsigned char)B_str[J]);

    if (strcmp(B_str, "YES") == 0) goto line_1110;
    goto line_1250;

line_1160:
    I_savings = I_savings - 160.0f;
    printf("\n");
    M1 = floorf((0.2f * gw_rnd() + 0.7f) * 100.0f + 0.5f) / 100.0f;
    E1 = floorf((0.2f * gw_rnd() + 0.65f) * 100.0f + 0.5f) / 100.0f;
    B1 = floorf((0.2f * gw_rnd() + 0.75f) * 100.0f + 0.5f) / 100.0f;
    D1 = floorf((0.2f * gw_rnd() + 0.8f) * 100.0f + 0.5f) / 100.0f;
    printf("SUPPLIES AT FORT HOCHELAGA COST $150.00.\n");
    printf("YOUR TRAVEL EXPENSES TO HOCHELAGA WERE $10.00.\n");
    goto line_1410;

line_1198:
    I_savings = I_savings - 140.0f;
    printf("\n");
    M1 = floorf((0.3f * gw_rnd() + 0.85f) * 100.0f + 0.5f) / 100.0f;
    E1 = floorf((0.15f * gw_rnd() + 0.8f) * 100.0f + 0.5f) / 100.0f;
    B1 = floorf((0.2f * gw_rnd() + 0.9f) * 100.0f + 0.5f) / 100.0f;
    P = (int)(10.0f * gw_rnd()) + 1;

    if (P <= 2) goto line_1216;
    if (P <= 6) goto line_1224;
    if (P <= 8) goto line_1226;
    if (P <= 10) goto line_1235;

line_1216:
    F[2] = 0.0f;
    printf("YOUR BEAVER WERE TOO HEAVY TO CARRY ACROSS\n");
    printf("THE PORTAGE.  YOU HAD TO LEAVE THE PELTS, BUT FOUND\n");
    printf("THEM STOLEN WHEN YOU RETURNED.\n");
    /* GOSUB 1244 */
    printf("SUPPLIES AT FORT STADACONA COST $125.00.\n");
    printf("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.\n");
    goto line_1414;

line_1224:
    printf("YOU ARRIVED SAFELY AT FORT STADACONA.\n");
    goto line_1239;

line_1226:
    /* GOSUB 1430 */
    for (J = 1; J <= 4; J++) F[J] = 0;
    printf("YOUR CANOE UPSET IN THE LACHINE RAPIDS.  YOU\n");
    printf("LOST ALL YOUR FURS.\n");
    /* GOSUB 1244 */
    printf("SUPPLIES AT FORT STADACONA COST $125.00.\n");
    printf("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.\n");
    goto line_1418;

line_1235:
    F[4] = 0.0f;
    printf("YOUR FOX PELTS WERE NOT CURED PROPERLY.\n");
    printf("NO ONE WILL BUY THEM.\n");

line_1239:
    /* GOSUB 1244 */
    printf("SUPPLIES AT FORT STADACONA COST $125.00.\n");
    printf("YOUR TRAVEL EXPENSES TO STADACONA WERE $15.00.\n");
    goto line_1410;

line_1250:
    I_savings = I_savings - 105.0f;
    printf("\n");
    M1 = floorf((0.15f * gw_rnd() + 1.05f) * 100.0f + 0.5f) / 100.0f;
    D1 = floorf((0.25f * gw_rnd() + 1.1f) * 100.0f + 0.5f) / 100.0f;
    P = (int)(10.0f * gw_rnd()) + 1;

    if (P <= 2) goto line_1281;
    if (P <= 6) goto line_1291;
    if (P <= 8) goto line_1295;
    if (P <= 10) goto line_1306;

line_1281:
    printf("YOU WERE ATTACKED BY A PARTY OF IROQUOIS.\n");
    printf("ALL PEOPLE IN YOUR TRADING GROUP WERE\n");
    printf("KILLED.  THIS ENDS THE GAME.\n");
    return 0;

line_1291:
    printf("YOU WERE LUCKY.  YOU ARRIVED SAFELY\n");
    printf("AT FORT NEW YORK.\n");
    goto line_1311;

line_1295:
    /* GOSUB 1430 */
    for (J = 1; J <= 4; J++) F[J] = 0;
    printf("YOU NARROWLY ESCAPED AN IROQUOIS RAIDING PARTY.\n");
    printf("HOWEVER, YOU HAD TO LEAVE ALL YOUR FURS BEHIND.\n");
    /* GOSUB 1320 */
    printf("SUPPLIES AT NEW YORK COST $80.00.\n");
    printf("YOUR TRAVEL EXPENSES TO NEW YORK WERE $25.00.\n");
    goto line_1418;

line_1306:
    B1 = B1 / 2.0f;
    M1 = M1 / 2.0f;
    printf("YOUR MINK AND BEAVER WERE DAMAGED ON YOUR TRIP.\n");
    printf("YOU RECEIVE ONLY HALF THE CURRENT PRICE FOR THESE FURS.\n");

line_1311:
    /* GOSUB 1320 */
    printf("SUPPLIES AT NEW YORK COST $80.00.\n");
    printf("YOUR TRAVEL EXPENSES TO NEW YORK WERE $25.00.\n");
    goto line_1410;

line_1410:
    printf("\n");
    printf("YOUR BEAVER SOLD FOR $%g\n", B1 * F[2]);
line_1414:
    printf("YOUR FOX SOLD FOR $%g\n", D1 * F[4]);
    printf("YOUR ERMINE SOLD FOR $%g\n", E1 * F[3]);
    printf("YOUR MINK SOLD FOR $%g\n", M1 * F[1]);

line_1418:
    I_savings = M1 * F[1] + B1 * F[2] + E1 * F[3] + D1 * F[4] + I_savings;
    printf("\n");
    printf("YOU NOW HAVE $%g INCLUDING YOUR PREVIOUS SAVINGS\n", I_savings);
    goto line_508;
}
