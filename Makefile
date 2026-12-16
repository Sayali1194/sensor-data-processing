CFLAGS = -std=c11 -Wall -Wextra

run: main.c sensor_data_processing.c
	$(CC) $(CFLAGS) -o sensor_demo $^ -lm
	./sensor_demo

test: test_sensor_data_processing.c sensor_data_processing.c
	$(CC) $(CFLAGS) -o test_runner $^ -lm
	./test_runner

.PHONY: run test
