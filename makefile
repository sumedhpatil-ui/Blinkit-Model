all:
	gcc main.c Models/avl.c Models/database.c Services/customer.c Services/rider.c Services/store.c Services/order.c -o blinkit

run:
	./blinkit

clean:
	rm -f blinkit