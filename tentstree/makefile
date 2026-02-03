CFLAGS := -Wall -Wextra -pedantic -std=c99 -Wfloat-equal -Wvla -g3 -fsanitize=address -fsanitize=undefined
# CFLAGS := -Wall -Wextra -pedantic -std=c99 -Wfloat-equal -Wvla -Werror -g3 -fsanitize=address -fsanitize=undefined
CC := gcc
# CC := clang

run: tt0_d tt1_d tt2_d tt3_d tt4_d tt5_d tt6_d tt7_d tt8_d tt9_d
	./tt0_d
	./tt1_d
	./tt2_d
	./tt3_d	
	./tt4_d
	./tt5_d
	./tt6_d
	./tt7_d
	./tt8_d
	./tt9_d
tt0_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=0 -o tt0_d

tt1_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=1 -o tt1_d

tt2_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=2 -o tt2_d

tt3_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=3 -o tt3_d

tt4_d: driver.c tt.c tentstrees.h # 你原本有的
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=4 -o tt4_d

tt5_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=5 -o tt5_d

tt6_d: driver.c tt.c tentstrees.h # 你原本有的
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=6 -o tt6_d

tt7_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=7 -o tt7_d

tt8_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=8 -o tt8_d

tt9_d: driver.c tt.c tentstrees.h
	$(CC) driver.c tt.c $(CFLAGS) -DBSIZE=9 -o tt9_d

clean:
	rm -f tt0_d tt1_d tt2_d tt3_d tt4_d tt5_d tt6_d tt7_d tt8_d tt9_d
