#pragma once
#include "CommonPrimitive.hpp"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace CommonLogger {
    inline thread_local u32 indentLevel = 0;
    inline thread_local char relativePath[256];
    inline const char* rootPath = nullptr;


    inline auto setRoot(const char* const inRoot) -> void {
        rootPath = inRoot;
    }

    inline auto relativeFile(const char* const inFile) -> const char* {
        if (!rootPath) {
            return inFile;
        }

        const usize rootLength = strlen(rootPath);
        usize fileIndex = 0;
        usize rootIndex = 0;

        while (rootIndex < rootLength && inFile[fileIndex] != '\0') {
            char fileChar = inFile[fileIndex];
            char rootChar = rootPath[rootIndex];

            if (fileChar == '\\') {
                fileChar = '/';
            }
            if (rootChar == '\\') {
                rootChar = '/';
            }

            if (tolower((unsigned char) fileChar) != tolower((unsigned char) rootChar)) {
                break;
            }

            ++fileIndex;
            ++rootIndex;
        }

        if (rootIndex < rootLength) {
            return inFile;
        }

        while ((inFile[fileIndex] == '/') || (inFile[fileIndex] == '\\')) {
            ++fileIndex;
        }

        usize outIndex = 0;
        while ((inFile[fileIndex] != '\0') && (outIndex < sizeof(relativePath) - 1)) {
            relativePath[outIndex++] = (inFile[fileIndex] == '\\') ? '/' : inFile[fileIndex];
            ++fileIndex;
        }
        relativePath[outIndex] = '\0';

        return relativePath;
    }

    inline auto write(const char* const inFile, const i32 inLine, const bool inIndented, const char* const inFormat, ...) -> void {
        if (!inFile || !inFormat) {
            return;
        }

        char buffer[512];
        usize used = 0;

        const int prefixLength = snprintf(buffer, sizeof(buffer), "[%s:%05d] ", relativeFile(inFile), inLine);
        if (prefixLength > 0) {
            used = (((usize) prefixLength) < sizeof(buffer)) ? ((usize) prefixLength) : (sizeof(buffer) - 1);
        }

        if (inIndented) {
            for (u32 index = 0; (index < indentLevel) && ((used + 3) < sizeof(buffer)); ++index) {
                buffer[used++] = ' ';
                buffer[used++] = ' ';
                buffer[used++] = '|';
            }

            if ((indentLevel > 0) && ((used + 1) < sizeof(buffer))) {
                buffer[used++] = ' ';
            }
        }

        va_list arguments;
        va_start(arguments, inFormat);
        const int messageLength = vsnprintf(buffer + used, sizeof(buffer) - used, inFormat, arguments);
        va_end(arguments);

        if (messageLength > 0) {
            const usize capacity = sizeof(buffer) - used;
            used += (((usize) messageLength) < capacity) ? ((usize) messageLength) : capacity - 1;
        }

        if (used < (sizeof(buffer) - 1)) {
            buffer[used++] = '\n';
        }

        fwrite(buffer, 1, used, stdout);
    }

    inline auto indentPush() -> void {
        ++indentLevel;
    }
    inline auto indentPop() -> void {
        if (indentLevel > 0) {
            --indentLevel;
        }
    }

    inline auto blockBegin(const char* const inFile, const i32 inLine, const char* const inText) -> void {
        write(inFile, inLine, true, "—————— %s ——————", inText);
        ++indentLevel;
    }
    inline auto blockEnd(const char* const inFile, const i32 inLine, const char* const inText) -> void {
        if (indentLevel > 0) {
            --indentLevel;
        }

        write(inFile, inLine, true, "—————— %s ——————", inText);
    }
}


#define LOGGER_LOG(...) \
    ::CommonLogger::write(__FILE__, __LINE__, true, __VA_ARGS__)
#define LOGGER_PURE_LOG(...) \
    ::CommonLogger::write(__FILE__, __LINE__, false, __VA_ARGS__)

#define CONCAT_IMPL(a, b) \
    a##b
#define CONCAT(a, b) \
    CONCAT_IMPL(a, b)
#define LOGGER_INDENT_BLOCK(text) \
    for (bool CONCAT(loggerBlock, __LINE__) = (::CommonLogger::blockBegin(__FILE__, __LINE__, text), true); \
        CONCAT(loggerBlock, __LINE__); \
        ::CommonLogger::blockEnd(__FILE__, __LINE__, text), CONCAT(loggerBlock, __LINE__) = false)