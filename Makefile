CC = gcc
CFLAGS = -Wall -g -MMD -MP
SRCDIR = src
OBJDIR = build
TARGET = main

SRC = $(wildcard $(SRCDIR)/*.c)
OBJ = $(SRC:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
DEP = $(OBJ:.o=.d)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $@

-include $(DEP)

clean:
	rm -rf $(OBJDIR) $(TARGET)

.PHONY: clean
