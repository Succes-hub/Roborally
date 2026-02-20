CXX      = g++

.DEFAULT_GOAL := all

SOURCES =
SOURCES += board.cpp
SOURCES += graph.cpp
SOURCES += solver.cpp

OBJECTS = $(SOURCES:.cpp=.o)

CXXFLAGS += -g -Wall -pedantic
LDFLAGS +=

$(OBJECTS) : %.o : %.cpp
	$(CXX) -MMD $(CXXFLAGS) -c $< -o $@

CLEAN_OBJECTS = $(OBJECTS)
TARGETS =

########## test_board ##########

TEST_BOARD_SOURCES = test_board.cpp
TEST_BOARD_OBJECTS = $(TEST_BOARD_SOURCES:.cpp=.o)

test_board : $(TEST_BOARD_OBJECTS) $(OBJECTS)
	$(CXX) $(TEST_BOARD_OBJECTS) $(OBJECTS) -o $@ $(LDFLAGS)

$(TEST_BOARD_OBJECTS): %.o : %.cpp
	$(CXX) -MMD $(CXXFLAGS) -c $< -o $@

all : test_board
TARGETS += test_board
CLEAN_OBJECTS += $(TEST_BOARD_OBJECTS)

########## test_solver ##########

TEST_SOLVER_SOURCES = test_solver.cpp
TEST_SOLVER_OBJECTS = $(TEST_SOLVER_SOURCES:.cpp=.o)

test_solver : $(TEST_SOLVER_OBJECTS) $(OBJECTS)
	$(CXX) $(TEST_SOLVER_OBJECTS) $(OBJECTS) -o $@ $(LDFLAGS)

$(TEST_SOLVER_OBJECTS): %.o : %.cpp
	$(CXX) -MMD $(CXXFLAGS) -c $< -o $@

all : test_solver
TARGETS += test_solver
CLEAN_OBJECTS += $(TEST_SOLVER_OBJECTS)

########## app ##########

APP_SOURCES = app.cpp
APP_OBJECTS = $(APP_SOURCES:.cpp=.o)

app : $(APP_OBJECTS) $(OBJECTS)
	$(CXX) -pthread $(APP_OBJECTS) $(OBJECTS) -o $@ $(LDFLAGS)

$(APP_OBJECTS): %.o : %.cpp
	$(CXX) -MMD $(CXXFLAGS) -c $< -o $@

all : app
TARGETS += app
CLEAN_OBJECTS += $(APP_OBJECTS)

########## cleanup ##########
DEPS = $(CLEAN_OBJECTS:.o=.d)

clean:
	@rm -f $(DEPS) $(TARGETS) $(CLEAN_OBJECTS)

-include $(DEPS)