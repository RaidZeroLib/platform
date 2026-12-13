# Configures, but doesn't link: the program reads dta.txt, which isn't one of its assets
v5_program(robot SOURCES asset-typo/main.cpp ASSETS static/data.txt PLATFORM test::platform)
