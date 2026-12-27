#ifndef STOCK_H
#define STOCK_H

void stock_menu(void);
int stock_in(int product_id, int quantity);
int stock_out(int product_id, int quantity);

#endif
