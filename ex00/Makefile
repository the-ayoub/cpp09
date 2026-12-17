NAME			= btc

CC				= c++
CFLAGS			= -Wall -Wextra -Werror -std=c++98 -g
INCLUDE			= -I.
DEPFLAGS		= -MMD -MP -MF $(DEPDIR)/$*.d

OBJDIR			= obj
DEPDIR			= deps

SRCS			= main.cpp BitcoinExchange.cpp
HEADERS			= BitcoinExchange.hpp

OBJS			= $(SRCS:%.cpp=$(OBJDIR)/%.o)
DEPS			= $(SRCS:%.cpp=$(DEPDIR)/%.d)

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $@
	@printf "\033[1;33mCPP09 EX00 [✔]\033[0m\n"

$(OBJDIR)/%.o: %.cpp $(HEADERS) Makefile
	@mkdir -p $(dir $@) $(DEPDIR)
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@rm -rf $(OBJDIR) $(DEPDIR)
	@printf "\033[1;33mCHAUU\033[0m\n"

fclean: clean
	@rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re