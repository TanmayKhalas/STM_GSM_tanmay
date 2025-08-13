export

# Define what we are building
TARGET = blinky_cmake

# Build input directories 
FIRMWARE_DIR := ${CURDIR}
@echo "Current Folder's Path: $(FIRMWARE_DIR)"
APP_INTERFACE_DIR := $(FIRMWARE_DIR)/app_interface
APPLICATION_DIR := $(FIRMWARE_DIR)/application
LINKER_DIR := $(FIRMWARE_DIR)
MCU_DIR := $(FIRMWARE_DIR)
TEST_DIR := tests
COVERAGE_DIR := $(TEST_DIR)/coverage
DOXYFILE := $(FIRMWARE_DIR)/Doxyfile

# Output directory
OUTPUT_DIR = docs

# Build output directores
BUILD_DIR := $(FIRMWARE_DIR)/build
EXE_DIR := bin
ANALYSIS_DIR := analytics

# List of the application headers and sources. The APP code should be 
# hardware independent so that it can be used on-target, in simulation,
# and in unit tests. C sources are included to allow for the use of
# vendor C code. 

C_INCLUDES := $(wildcard $(MCU_DIR)/Core/Inc/main.h)
C_INCLUDES += $(wildcard $(MCU_DIR)/Core/Inc/gsm_fsm.h)
# $(wildcard app_interface/Inc/*.h)\
# $(wildcard Drivers/STM32U5xx_HAL_Driver/Inc/*.h)\
# $(wildcard Drivers/STM32U5xx_HAL_Driver/Inc/Legacy/*.h)\
# $(wildcard Drivers/CMSIS/Device/ST/STM32U5xx/Include/*.h)\
# $(wildcard Drivers/CMSIS/Include/*.h)  

# List of the microcontroller headers and sources. The MCU code should be
# hardware dependent and should be able to be used on-target.
# NOTE: The following looks messy because of how STM32CubeMx generates code
MCU_HEADERS   := $(shell find $(MCU_DIR) -type f -name '*.h*')#$(wildcard $(MCU_DIR)/*.h*)
MCU_SOURCES   := $(wildcard $(MCU_DIR)/*.cpp)
MCU_C_SOURCES := $(wildcard $(MCU_DIR)/Core/Src/*.c)
MCU_C_SOURCES += $(wildcard $(MCU_DIR)/Drivers/STM32U5xx_HAL_Driver/Src/*.c)
MCU_ASSEMBLY  := $(wildcard $(MCU_DIR)/*.[sS])
MCU_INCLUDES := $(patsubst %,-I%,$(sort $(dir $(MCU_HEADERS))))

# List of the test headers and sources. The TEST code should be
# hardware independent and should be able to be used in the test harness
TEST_HEADERS := $(wildcard $(TEST_DIR)/*.h*)
TEST_SOURCES := $(wildcard $(TEST_DIR)/*.c)
TEST_SOURCES += $(wildcard $(TEST_DIR)/*.cpp)
TEST_INCLUDES := $(patsubst %,-I%,$(sort $(dir $(TEST_HEADERS))))

# Gcov and Gcovr flags
GCOVR_EXCLUDE_DIR = '($(TEST_DIR))'
GCOVR_EXCLUDE_FLAG := --exclude $(GCOVR_EXCLUDE_DIR)
GCOVR_FLAGS := $(GCOVR_EXCLUDE_FLAG) --txt --html-details --html=$(COVERAGE_DIR)/coverage.html
# GCOVR_FLAGS := --txt --html-details --html=$(COVERAGE_DIR)/coverage.html

MCU_APP_SOURCES := $(MCU_DIR)/Core/Src/main.c
MCU_APP_SOURCES += $(MCU_DIR)/Core/Src/fsm.c
# MCU_APP_SOURCES += $(MCU_DIR)/Core/Src/Middle_Layer.c
# MCU_APP_SOURCES += $(MCU_DIR)/Core/Src/NRF_Cmd_Parsing.c
# MCU_APP_SOURCES += $(MCU_DIR)/Core/Src/Optic_Cmd_Parsing.c


MCU_INCLUDES_PATH := -I $(MCU_DIR)/Core/Inc/
# MCU_INCLUDES_PATH += -I $(MCU_DIR)/Drivers/STM32U5xx_HAL_Driver/Inc/ 
# MCU_INCLUDES_PATH += -I $(MCU_DIR)/Drivers/STM32U5xx_HAL_Driver/Inc/Legacy/ 
# MCU_INCLUDES_PATH += -I $(MCU_DIR)/Drivers/CMSIS/Device/ST/STM32U5xx/Include/
# MCU_INCLUDES_PATH += -I $(MCU_DIR)/Drivers/CMSIS/Include/

#######################################
# build targets
#######################################

.PHONY: all clean mccabe_analysis doxygen unit_tests docker_image docker_run cppcheck documentation format

all: release

clean:
	-rm -fR $(BUILD_DIR)
	-rm -fR $(EXE_DIR)
	-rm -fR $(COVERAGE_DIR)
	-rm -fR $(OUTPUT_DIR)

release:
	$(MAKE) -j -f ./$@.mk
		
mccabe_analysis:
	@pmccabe -vt $(MCU_APP_SOURCES)
	
# Doxygen target
doxygen:
	doxygen $(DOXYFILE)

unit_tests:
	-rm -fR $(TEST_DIR)/lib
	-rm -fR $(TEST_DIR)/obj
	$(MAKE) -j CC=gcc -f $(TEST_DIR)/cpputest.mk
	mkdir -p $(COVERAGE_DIR)
	@gcovr $(GCOVR_FLAGS)

cppcheck:
	cppcheck --quiet --xml --enable=style --addon=./misra.json $(MCU_INCLUDES_PATH) \
	 $(MCU_APP_SOURCES) max-configs=25 2>./err.xml

cppcheck-report:
	/usr/bin/cppcheck-htmlreport --file=err.xml --title=LibreOffice --report-dir=cppcheck_report

docker_image:
	docker build -t pulkitaras/cicd-dev .

format:
	clang-format -i -style=file $(MCU_APP_SOURCES)

docker_run:
	docker run --rm -it --privileged \
	-v "${CURDIR}:/home/app" \
	-v "/dev/bus/usb:/dev/bus/usb" \
	pulkitaras/cicd-dev:v2 bash

#######################################
# dependencies
#######################################
-include $(wildcard $(BUILD_DIR)/*.d)

# *** EOF ***
