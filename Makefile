# 컴파일러와 옵션
CC = g++
CFLAGS = -Wall -g

# 최종 실행파일 이름
TARGET = game

# 개별 오브젝트 파일들

OBJS =  main.o  Server.o  Support.o  UI.o  Character.o -lncurses

# 1. 최종 타겟: my_timer 실행파일
$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

# 2. 개별 오브젝트 생성 규칙
main.o: main.cpp UI.h
	$(CC) $(CFLAGS) -c main.cpp -o main.o

UI.o: UI.cpp UI.h
	$(CC) $(CFLAGS) -c UI.cpp -o UI.o

Support.o: Support.cpp Support.h
	$(CC) $(CFLAGS) -c Support.cpp -o Support.o

Server.o: Server.cpp  Server.h
	$(CC) $(CFLAGS) -c Server.cpp -o Server.o

Character.o: Character.cpp  Character.h
	$(CC) $(CFLAGS) -c Character.cpp -o Character.o

# 3. 청소용
clean:
	rm -f *.o $(TARGET)

