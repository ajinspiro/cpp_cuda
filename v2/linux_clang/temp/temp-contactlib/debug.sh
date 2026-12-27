clang++ \
--std=gnu++23 \
-Iinclude \
-g \
-O1 \
-fno-omit-frame-pointer \
-fsanitize=address \
ContactLibConnection.cpp \
main.cpp \
-o contactlib \
-lsqlite3