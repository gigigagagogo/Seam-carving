CC = gcc
INCDIR = inc
CFLAGS = -Wall -g -O2 -MMD -MP -I$(INCDIR)
SRCDIR = src
OBJDIR = build
TARGET = main

SRC = $(wildcard $(SRCDIR)/*.c)
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
DEP = $(OBJ:.o=.d)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) -lm

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $@

-include $(DEP)

clean:
	rm -rf $(OBJDIR) $(TARGET)

massif: $(TARGET)
	./scripts/run_massif.sh

.PHONY: clean massif
