/*
Copyright (c) 2024 Luke Philipsen

Permission to use, copy, modify, and/or distribute this software for
any purpose with or without fee is hereby granted.

THE SOFTWARE IS PROVIDED “AS IS” AND THE AUTHOR DISCLAIMS ALL
WARRANTIES WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES
OF MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE
FOR ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY
DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN
AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT
OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
*/

#ifndef HOXML_H
    #define HOXML_H

#include <stdlib.h>
#include <string.h>

#ifndef HOXML_DECL
    #define HOXML_DECL
#endif

#ifdef __cplusplus
    extern "C" {
#endif

typedef enum {
    HOXML_ERROR_INVALID_INPUT = -9,
    HOXML_ERROR_INTERNAL = -8,
    HOXML_ERROR_INSUFFICIENT_MEMORY = -7,
    HOXML_ERROR_UNEXPECTED_EOF = -6,
    HOXML_ERROR_SYNTAX = -5,
    HOXML_ERROR_ENCODING = -4,
    HOXML_ERROR_TAG_MISMATCH = -3,
    HOXML_ERROR_INVALID_DOCUMENT_TYPE_DECLARATION = -2,
    HOXML_ERROR_INVALID_DOCUMENT_DECLARATION = -1,
    HOXML_END_OF_DOCUMENT = 0,
    HOXML_ELEMENT_BEGIN,
    HOXML_ELEMENT_END,
    HOXML_ATTRIBUTE,
    HOXML_PROCESSING_INSTRUCTION_BEGIN,
    HOXML_PROCESSING_INSTRUCTION_END
} hoxml_code_t;

typedef struct {

    char* tag;
    char* attribute;
    char* value;
    char* content;
    int line;
    int column;
    int depth;

    int is_initialized;
    const char* xml;
    size_t xml_length;
    int encoding;
    const char* iterator;
    char* buffer;
    size_t buffer_length;
    char* reference_start;
    char* stack;
    int state;
    int post_state;
    int return_state;
    int error_return_state;
    unsigned long stream;
    size_t stream_length;
    unsigned newline_character;
} hoxml_context_t;

HOXML_DECL void hoxml_init(hoxml_context_t* context, void* buffer, size_t buffer_length);

HOXML_DECL void hoxml_realloc(hoxml_context_t* context, void* buffer, size_t buffer_length);

HOXML_DECL hoxml_code_t hoxml_parse(hoxml_context_t* context, const char* xml, size_t xml_length);

#ifdef __cplusplus
    }
#endif

#ifdef HOXML_IMPLEMENTATION

enum {

    HOXML_STATE_ERROR_INTERNAL = -8,
    HOXML_STATE_ERROR_INSUFFICIENT_MEMORY = -7,
    HOXML_STATE_ERROR_UNEXPECTED_EOF = -6,
    HOXML_STATE_ERROR_SYNTAX = -5,
    HOXML_STATE_ERROR_ENCODING = -4,
    HOXML_STATE_ERROR_TAG_MISMATCH = -3,
    HOXML_STATE_ERROR_INVALID_DOCUMENT_TYPE_DECLARATION = -2,
    HOXML_STATE_ERROR_INVALID_DOCUMENT_DECLARATION = -1,
    HOXML_STATE_NONE = 0,
    HOXML_STATE_UTF8_BOM1,
    HOXML_STATE_UTF8_BOM2,
    HOXML_STATE_UTF16BE_BOM,
    HOXML_STATE_UTF16LE_BOM,
    HOXML_STATE_TAG_BEGIN,
    HOXML_STATE_TAG_END,
    HOXML_STATE_ELEMENT_NAME1,
    HOXML_STATE_ELEMENT_NAME2,
    HOXML_STATE_ATTRIBUTE_NAME1,
    HOXML_STATE_ATTRIBUTE_NAME2,
    HOXML_STATE_ATTRIBUTE_ASSIGNMENT,
    HOXML_STATE_ATTRIBUTE_VALUE,
    HOXML_STATE_OPEN_TAG,
    HOXML_STATE_COMMENT_CDATA_OR_DTD_BEGIN,
    HOXML_STATE_COMMENT_BEGIN,
    HOXML_STATE_COMMENT,
    HOXML_STATE_COMMENT_END1,
    HOXML_STATE_COMMENT_END2,
    HOXML_STATE_CDATA_BEGIN1,
    HOXML_STATE_CDATA_BEGIN2,
    HOXML_STATE_CDATA_BEGIN3,
    HOXML_STATE_CDATA_BEGIN4,
    HOXML_STATE_CDATA_BEGIN5,
    HOXML_STATE_CDATA_BEGIN6,
    HOXML_STATE_CDATA_CONTENT,
    HOXML_STATE_CDATA_END1,
    HOXML_STATE_CDATA_END2,
    HOXML_STATE_REFERENCE_BEGIN,
    HOXML_STATE_REFERENCE_ENTITY,
    HOXML_STATE_REFERENCE_NUMERIC,
    HOXML_STATE_REFERENCE_HEX,
    HOXML_STATE_PROCESSING_INSTRUCTION_BEGIN,
    HOXML_STATE_PROCESSING_INSTRUCTION_TARGET1,
    HOXML_STATE_PROCESSING_INSTRUCTION_TARGET2,
    HOXML_STATE_PROCESSING_INSTRUCTION_CONTENT,
    HOXML_STATE_PROCESSING_INSTRUCTION_END,
    HOXML_STATE_DTD_BEGIN1,
    HOXML_STATE_DTD_BEGIN2,
    HOXML_STATE_DTD_BEGIN3,
    HOXML_STATE_DTD_BEGIN4,
    HOXML_STATE_DTD_BEGIN5,
    HOXML_STATE_DTD_BEGIN6,
    HOXML_STATE_DTD_BEGIN7,
    HOXML_STATE_DTD_BEGIN8,
    HOXML_STATE_DTD_NAME,
    HOXML_STATE_DTD_CONTENT,
    HOXML_STATE_DTD_OPEN_BRACKET,
    HOXML_STATE_DONE,

    HOXML_POST_STATE_TAG_END,
    HOXML_POST_STATE_ATTRIBUTE_END
};

enum {
    HOXML_FLAG_END_TAG = 1,
    HOXML_FLAG_EMPTY_ELEMENT = 2,
    HOXML_FLAG_PROCESSING_INSTRUCTION = 4,
    HOXML_FLAG_DOUBLE_QUOTE = 8,
    HOXML_FLAG_TERMINATED = 16,
    HOXML_FLAG_BEGUN = 32,
    HOXML_FLAG_INCREMENT_DEPTH = 64,
    HOXML_FLAG_DECREMENT_DEPTH = 128
};

enum {
    HOXML_ENC_UNKNOWN = 0,
    HOXML_ENC_UTF_8,
    HOXML_ENC_UTF_16_LE,
    HOXML_ENC_UTF_16_BE
};

enum {
    HOXML_CASE_SENSITIVE = 0,
    HOXML_CASE_INSENSITIVE
};

enum {
    HOXML_REF_TYPE_ENTITY = 0,
    HOXML_REF_TYPE_NUMERIC,
    HOXML_REF_TYPE_HEX
};

struct _hoxml_node_t;
typedef struct _hoxml_node_t {
    struct _hoxml_node_t* parent;
    char* end;
    int flags;
    char tag;
} hoxml_node_t;

typedef struct {
    unsigned encoded;
    unsigned codepoint;
    size_t bytes;
} hoxml_character_t;

#ifndef UINT32_MAX
    #define UINT32_MAX (0xffffffff)
#endif
#define HOXML_STACK ((hoxml_node_t*)context->stack)
#define HOXML_TO_LOWER(c) (c >= 'A' && c <= 'Z' ? c + 32 : c)
#define HOXML_IS_NEW_LINE(c) (c == 0x0A || c == 0x0D)
#define HOXML_IS_WHITESPACE(c) (c == 0x20 || c == 0x09 || HOXML_IS_NEW_LINE(c))
#define HOXML_IS_ASCII_CHAR(c) (c >= 0x21 && c <= 0x7F)
#define HOXML_IS_CHAR_DATA(c) (c != '<' && c != '&')
#define HOXML_IS_ALPHA(c) ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
#define HOXML_IS_NUMERIC(c) (c >= '0' && c <= '9')
#define HOXML_IS_NAME_START_CHAR(c) (HOXML_IS_ALPHA(c) || c == ':' || c == '_' || (c >= 0xC0 && c <= 0xD6) || \
    (c >= 0xD8 && c <= 0xF6) || c >= 0xF8)
#define HOXML_IS_NAME_CHAR(c) (HOXML_IS_NAME_START_CHAR(c) || c == '-' || c == '.'|| HOXML_IS_NUMERIC(c))
#define HOXML_IS_HEX_CHAR(c) (HOXML_IS_NUMERIC(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))
#define HOXML_IS_VALUE_CHAR_DATA(f, c) (HOXML_IS_CHAR_DATA(c) && ((f & HOXML_FLAG_DOUBLE_QUOTE && c != '"') || \
    c != '\''))

void hoxml_push_stack(hoxml_context_t* context);
void hoxml_pop_stack(hoxml_context_t* context);
void hoxml_append_character(hoxml_context_t* context, hoxml_character_t c);
void hoxml_append_terminator(hoxml_context_t* context);
void hoxml_end_reference(hoxml_context_t* context, int type);
void hoxml_begin_tag(hoxml_context_t* context);
hoxml_code_t hoxml_end_tag(hoxml_context_t* context);
int hoxml_post_state_cleanup(hoxml_context_t* context);
hoxml_character_t hoxml_decode_character(const char* str, size_t str_length, int encoding);
hoxml_character_t hoxml_encode_character(unsigned codepoint, int encoding);
char* hoxml_to_ascii(const char* str, int encoding);
size_t hoxml_strlen(const char* str, int encoding);
int hoxml_strcmp(const char* str1, int encoding1, const char* str2, int encoding2, int sensitivity);
const char* hoxml_strstr(const char* haystack, int haystack_encoding, const char* needle, int needle_encoding,
    int sensitivity);
#ifdef HOXML_DEBUG
    #include <stdio.h>
    #define HOXML_LOG_STATE(s) printf("%s\n", s);
#else
    #define HOXML_LOG_STATE(s)
#endif

HOXML_DECL void hoxml_init(hoxml_context_t* context, void* buffer, size_t buffer_length) {
    if (context == NULL || buffer == NULL || buffer_length <= 0)
        return;

    memset(context, 0, sizeof(hoxml_context_t));
    context->buffer = (char*)buffer;
    context->buffer_length = buffer_length;
    context->line = 1;
    context->is_initialized = 1;
    memset(buffer, 0, buffer_length);
}

HOXML_DECL void hoxml_realloc(hoxml_context_t* context, void* buffer, size_t buffer_length) {
    hoxml_node_t* node;

    if (context == NULL || context->is_initialized == 0 || buffer == NULL || buffer_length <= context->buffer_length)
        return;

    node = HOXML_STACK;
    while (node != NULL) {
        hoxml_node_t* parent = node->parent;
        node->end = (char*)buffer + (node->end - context->buffer);
        if (node->parent != NULL)
            node->parent = (hoxml_node_t*)((char*)buffer + ((char*)node->parent - context->buffer));
        node = parent;
    }

    if (context->tag != NULL)
        context->tag = (char*)buffer + (context->tag - context->buffer);
    if (context->attribute != NULL)
        context->attribute = (char*)buffer + (context->attribute - context->buffer);
    if (context->value != NULL)
        context->value = (char*)buffer + (context->value - context->buffer);
    if (context->content != NULL)
        context->content = (char*)buffer + (context->content - context->buffer);
    if (context->reference_start != NULL)
        context->reference_start = (char*)buffer + (context->reference_start - context->buffer);
    if (context->stack != NULL)
        context->stack = (char*)buffer + (context->stack - context->buffer);

    memset(buffer, 0, buffer_length);
    memcpy(buffer, context->buffer, context->buffer_length);
    context->buffer = (char*)buffer;
    context->buffer_length = buffer_length;

    if (context->state == HOXML_STATE_ERROR_INSUFFICIENT_MEMORY) {
        context->state = context->error_return_state;
        context->error_return_state = HOXML_STATE_NONE;
    }
}

HOXML_DECL hoxml_code_t hoxml_parse(hoxml_context_t* context, const char* xml, const size_t xml_length) {
    const char* previous_iterator;
    size_t previous_stream_length;

    if (context == NULL || context->is_initialized == 0 || xml == NULL || xml_length == 0)
        return HOXML_ERROR_INVALID_INPUT;

    if (HOXML_STACK != NULL) {
        if (HOXML_STACK->flags & HOXML_FLAG_INCREMENT_DEPTH) {
            context->depth += 1;
            HOXML_STACK->flags &= ~HOXML_FLAG_INCREMENT_DEPTH;
        }

        if (HOXML_STACK->flags & HOXML_FLAG_DECREMENT_DEPTH) {
            context->depth -= 1;
            HOXML_STACK->flags &= ~HOXML_FLAG_DECREMENT_DEPTH;
        }
    }

    switch (context->state) {

        case HOXML_STATE_ERROR_UNEXPECTED_EOF: {
            unsigned long stream;
            size_t bytes_to_copy;
            hoxml_character_t c;

            stream = context->stream;

            bytes_to_copy = 4;
            if (bytes_to_copy > xml_length)
                bytes_to_copy = xml_length;
            if (context->stream_length > 0) {

                bytes_to_copy -= context->stream_length;

                memcpy((char*)&stream + context->stream_length, xml, bytes_to_copy);
            }
            else {

                memcpy(&stream, xml, bytes_to_copy);
            }
            c = hoxml_decode_character((const char*)&stream, xml_length, context->encoding);

            if (c.codepoint == 0 || c.codepoint == UINT32_MAX)
                return HOXML_ERROR_UNEXPECTED_EOF;
            context->state = context->error_return_state;
            context->error_return_state = HOXML_STATE_NONE;

        } break;
        case HOXML_STATE_DONE: return HOXML_END_OF_DOCUMENT;
        case HOXML_STATE_ERROR_INTERNAL: return HOXML_ERROR_INTERNAL;
        case HOXML_STATE_ERROR_INSUFFICIENT_MEMORY: return HOXML_ERROR_INSUFFICIENT_MEMORY;
        case HOXML_STATE_ERROR_SYNTAX: return HOXML_ERROR_SYNTAX;
        case HOXML_STATE_ERROR_ENCODING: return HOXML_ERROR_ENCODING;
        case HOXML_STATE_ERROR_TAG_MISMATCH: return HOXML_ERROR_TAG_MISMATCH;
        case HOXML_STATE_ERROR_INVALID_DOCUMENT_DECLARATION: return HOXML_ERROR_INVALID_DOCUMENT_DECLARATION;
    }

    if (hoxml_post_state_cleanup(context))
        return HOXML_END_OF_DOCUMENT;

    if (context->xml != xml) {

        context->xml = xml;
        context->xml_length = xml_length;
        context->iterator = xml;
    }

    previous_iterator = context->iterator;
    previous_stream_length = context->stream_length;
    while (context->state >= HOXML_STATE_NONE && context->state <= HOXML_STATE_DONE) {
        size_t bytes_remaining, bytes_to_copy;
        hoxml_character_t c;

        if (((context->state >= HOXML_STATE_TAG_BEGIN && context->state <= HOXML_STATE_OPEN_TAG) ||
                (context->state >= HOXML_STATE_REFERENCE_BEGIN && context->state <= HOXML_STATE_REFERENCE_HEX)) &&
                context->stack == NULL) {

            context->state = HOXML_STATE_ERROR_INTERNAL;
            return HOXML_ERROR_INTERNAL;
        }

        bytes_remaining = (size_t)(context->xml_length - (context->iterator - context->xml));

        bytes_to_copy = 4;
        if (bytes_to_copy > bytes_remaining)
            bytes_to_copy = bytes_remaining;
        if (context->stream_length > 0) {

            bytes_to_copy -= context->stream_length;

            memcpy((char*)&(context->stream) + context->stream_length, context->iterator, bytes_to_copy);
        }
        else {

            memcpy(&(context->stream), context->iterator, bytes_to_copy);
        }
        c = hoxml_decode_character((const char*)&(context->stream), bytes_remaining, context->encoding);

        if (c.codepoint == 0 || c.codepoint == UINT32_MAX) {
            context->stream_length = bytes_to_copy;
            context->error_return_state = context->state;
            context->state = HOXML_STATE_ERROR_UNEXPECTED_EOF;
            return HOXML_ERROR_UNEXPECTED_EOF;
        } else if (HOXML_IS_NEW_LINE(c.codepoint)) {
            if (context->newline_character == 0)
                context->newline_character = c.codepoint;
            if (c.codepoint == context->newline_character)
                context->line++;
            context->column = 0;
        } else
            context->column++;

        previous_iterator = context->iterator;
        previous_stream_length = context->stream_length;
        context->iterator += c.bytes - context->stream_length;
        context->stream_length = 0;

        #ifdef HOXML_DEBUG
        {
            char debugCodepoint = HOXML_IS_NEW_LINE(c.codepoint) ? ' ' : c.codepoint;
            printf("  %c [%08X] [L%02dC%02d] -> ", debugCodepoint, c.codepoint, context->line, context->column);
        }
        #endif

        switch(context->state) {
        case HOXML_STATE_NONE:
            HOXML_LOG_STATE("HOXML_STATE_NONE")
            if (c.codepoint == '<')
                hoxml_begin_tag(context);
            else if (c.encoded == 0xEF) {
                context->state = HOXML_STATE_UTF8_BOM1;
                context->column--;
            } else if (c.encoded == 0xFE) {
                context->state = HOXML_STATE_UTF16BE_BOM;
                context->column--;
            } else if (c.encoded == 0xFF) {
                context->state = HOXML_STATE_UTF16LE_BOM;
                context->column--;
            } else if (!HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_UTF8_BOM1:
            HOXML_LOG_STATE("HOXML_STATE_UTF8_BOM1")
            context->column--;
            if (c.encoded == 0xBB)
                context->state = HOXML_STATE_UTF8_BOM2;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_UTF8_BOM2:
            HOXML_LOG_STATE("HOXML_STATE_UTF8_BOM2")
            context->column--;
            if (c.encoded == 0xBF) {
                context->state = HOXML_STATE_NONE;
                context->encoding = HOXML_ENC_UTF_8;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_UTF16BE_BOM:
            HOXML_LOG_STATE("HOXML_STATE_UTF16BE_BOM")
            context->column--;
            if (c.encoded == 0xFF) {
                context->state = HOXML_STATE_NONE;
                context->encoding = HOXML_ENC_UTF_16_BE;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_UTF16LE_BOM:
            HOXML_LOG_STATE("HOXML_STATE_UTF16LE_BOM")
            context->column--;
            if (c.encoded == 0xFE) {
                context->state = HOXML_STATE_NONE;
                context->encoding = HOXML_ENC_UTF_16_LE;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_TAG_BEGIN:
            HOXML_LOG_STATE("HOXML_STATE_TAG_BEGIN")
            if (c.codepoint == '?') {
                context->state = HOXML_STATE_PROCESSING_INSTRUCTION_BEGIN;
                HOXML_STACK->flags |= HOXML_FLAG_PROCESSING_INSTRUCTION;
            } else if (c.codepoint == '/')
                HOXML_STACK->flags |= HOXML_FLAG_END_TAG;
            else if (c.codepoint == '!')
                context->state = HOXML_STATE_COMMENT_CDATA_OR_DTD_BEGIN;
            else if (HOXML_IS_NAME_START_CHAR(c.codepoint)) {
                hoxml_append_character(context, c);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_ELEMENT_NAME1;
                    context->tag = &(HOXML_STACK->tag);
                }
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ELEMENT_NAME1:
            HOXML_LOG_STATE("HOXML_STATE_ELEMENT_NAME1")
            if (c.codepoint == '>') {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE)
                    return hoxml_end_tag(context);
            } else if (c.codepoint == '/') {
                if (HOXML_STACK->flags & HOXML_FLAG_END_TAG)
                    context->state = HOXML_STATE_ERROR_SYNTAX;
                else {
                    hoxml_append_terminator(context);
                    if (context->state >= HOXML_STATE_NONE) {
                        HOXML_STACK->flags |= HOXML_FLAG_EMPTY_ELEMENT;
                        return HOXML_ELEMENT_BEGIN;
                    }
                }
            } else if (HOXML_IS_WHITESPACE(c.codepoint)) {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_ELEMENT_NAME2;
                    HOXML_STACK->flags |= HOXML_FLAG_BEGUN;
                    return HOXML_ELEMENT_BEGIN;
                }
            } else if (HOXML_IS_NAME_CHAR(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ELEMENT_NAME2:
            HOXML_LOG_STATE("HOXML_STATE_ELEMENT_NAME2")
            if (c.codepoint == '>') {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE) {

                    if (HOXML_STACK->flags & HOXML_FLAG_BEGUN &&
                            !(HOXML_STACK->flags & HOXML_FLAG_EMPTY_ELEMENT)) {
                        hoxml_end_tag(context);
                        hoxml_post_state_cleanup(context);
                    } else
                        return hoxml_end_tag(context);
                }
            } else if (c.codepoint == '/') {
                if (HOXML_STACK->flags & HOXML_FLAG_END_TAG)
                    context->state = HOXML_STATE_ERROR_SYNTAX;
                else
                    HOXML_STACK->flags |= HOXML_FLAG_EMPTY_ELEMENT;
            } else if (HOXML_IS_NAME_START_CHAR(c.codepoint)) {
                hoxml_append_character(context, c);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_ATTRIBUTE_NAME1;
                    context->attribute = HOXML_STACK->end;
                }
            } else if (!HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ATTRIBUTE_NAME1:
            HOXML_LOG_STATE("HOXML_STATE_ATTRIBUTE_NAME1")
            if (c.codepoint == '=') {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_ATTRIBUTE_ASSIGNMENT;
            } else if (HOXML_IS_NAME_CHAR(c.codepoint))
                hoxml_append_character(context, c);
            else if (HOXML_IS_WHITESPACE(c.codepoint)) {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_ATTRIBUTE_NAME2;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ATTRIBUTE_NAME2:
            HOXML_LOG_STATE("HOXML_STATE_ATTRIBUTE_NAME2")
            if (c.codepoint == '=')
                context->state = HOXML_STATE_ATTRIBUTE_ASSIGNMENT;
            else if (!HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ATTRIBUTE_ASSIGNMENT:
            HOXML_LOG_STATE("HOXML_STATE_ATTRIBUTE_ASSIGNMENT")
            if (c.codepoint == '"' || c.codepoint == '\'') {
                context->state = HOXML_STATE_ATTRIBUTE_VALUE;
                if (c.codepoint == '"')
                    HOXML_STACK->flags |= HOXML_FLAG_DOUBLE_QUOTE;
                else
                    HOXML_STACK->flags &= ~HOXML_FLAG_DOUBLE_QUOTE;
                context->value = HOXML_STACK->end + 1;
            }
            else if (!HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_ATTRIBUTE_VALUE:
            HOXML_LOG_STATE("HOXML_STATE_ATTRIBUTE_VALUE")
            if ((HOXML_STACK->flags & HOXML_FLAG_DOUBLE_QUOTE && c.codepoint == '"') || (!(HOXML_STACK->flags &
                    HOXML_FLAG_DOUBLE_QUOTE) && c.codepoint == '\'')) {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_ELEMENT_NAME2;
                    context->post_state = HOXML_POST_STATE_ATTRIBUTE_END;
                    return HOXML_ATTRIBUTE;
                }
            } else if (c.codepoint == '&') {
                context->state = HOXML_STATE_REFERENCE_BEGIN;
                context->return_state = HOXML_STATE_ATTRIBUTE_VALUE;
            } else if (HOXML_IS_VALUE_CHAR_DATA(HOXML_STACK->flags, c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_OPEN_TAG:
            HOXML_LOG_STATE("HOXML_STATE_OPEN_TAG")
            if (c.codepoint == '<')
                hoxml_begin_tag(context);
            else if (c.codepoint == '&') {
                context->state = HOXML_STATE_REFERENCE_BEGIN;
                context->return_state = HOXML_STATE_OPEN_TAG;
            } else if (HOXML_IS_CHAR_DATA(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_COMMENT_CDATA_OR_DTD_BEGIN:
            HOXML_LOG_STATE("HOXML_STATE_COMMENT_CDATA_OR_DTD_BEGIN")
            if (c.codepoint == '-')
                context->state = HOXML_STATE_COMMENT_BEGIN;
            else if (c.codepoint == '[')
                context->state = HOXML_STATE_CDATA_BEGIN1;
            else if (c.codepoint == 'D') {
                if (context->return_state != HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_ERROR_INVALID_DOCUMENT_TYPE_DECLARATION;
                    return HOXML_ERROR_INVALID_DOCUMENT_TYPE_DECLARATION;
                } else
                    context->state = HOXML_STATE_DTD_BEGIN1;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_COMMENT_BEGIN:
            HOXML_LOG_STATE("HOXML_STATE_COMMENT_BEGIN")
            hoxml_pop_stack(context);
            if (c.codepoint == '-')
                context->state = HOXML_STATE_COMMENT;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_COMMENT:
            HOXML_LOG_STATE("HOXML_STATE_COMMENT")
            if (c.codepoint == '-')
                context->state = HOXML_STATE_COMMENT_END1;
            else
                context->state = HOXML_STATE_COMMENT;
            break;
        case HOXML_STATE_COMMENT_END1:
            HOXML_LOG_STATE("HOXML_STATE_COMMENT_END1")
            if (c.codepoint == '-')
                context->state = HOXML_STATE_COMMENT_END2;
            else
                context->state = HOXML_STATE_COMMENT;
            break;
        case HOXML_STATE_COMMENT_END2:
            HOXML_LOG_STATE("HOXML_STATE_COMMENT_END2")
            if (c.codepoint == '>')
                context->state = context->return_state;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN1:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN1")
            hoxml_pop_stack(context);
            if (c.codepoint == 'C')
                context->state = HOXML_STATE_CDATA_BEGIN2;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN2:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN2")
            if (c.codepoint == 'D')
                context->state = HOXML_STATE_CDATA_BEGIN3;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN3:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN3")
            if (c.codepoint == 'A')
                context->state = HOXML_STATE_CDATA_BEGIN4;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN4:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN4")
            if (c.codepoint == 'T')
                context->state = HOXML_STATE_CDATA_BEGIN5;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN5:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN5")
            if (c.codepoint == 'A')
                context->state = HOXML_STATE_CDATA_BEGIN6;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_BEGIN6:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_BEGIN6")
            if (c.codepoint == '[')
                context->state = HOXML_STATE_CDATA_CONTENT;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_CDATA_CONTENT:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_CONTENT")
            hoxml_append_character(context, c);
            if (context->state >= HOXML_STATE_NONE) {
                if (c.codepoint == ']')
                    context->state = HOXML_STATE_CDATA_END1;
            } break;
        case HOXML_STATE_CDATA_END1:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_END1")
            hoxml_append_character(context, c);
            if (context->state >= HOXML_STATE_NONE) {
                if (c.codepoint == ']')
                    context->state = HOXML_STATE_CDATA_END2;
                else
                    context->state = HOXML_STATE_CDATA_CONTENT;
            } break;
        case HOXML_STATE_CDATA_END2:
            HOXML_LOG_STATE("HOXML_STATE_CDATA_END2")
            if (c.codepoint == '>') {
                size_t bytes;

                context->state = HOXML_STATE_OPEN_TAG;

                bytes = context->encoding == HOXML_ENC_UTF_16_LE || context->encoding == HOXML_ENC_UTF_16_BE ? 4 : 2;

                memset(HOXML_STACK->end - bytes + 1, 0, bytes);
                HOXML_STACK->end -= bytes;
            } else {
                hoxml_append_character(context, c);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_CDATA_CONTENT;
            } break;
        case HOXML_STATE_REFERENCE_BEGIN:
            HOXML_LOG_STATE("HOXML_STATE_REFERENCE_BEGIN")
            context->reference_start = HOXML_STACK->end + 1;
            if (c.codepoint == '#')
                context->state = HOXML_STATE_REFERENCE_NUMERIC;

            else if (c.codepoint == 'a' || c.codepoint == 'g' || c.codepoint == 'l' || c.codepoint == 'q') {
                hoxml_append_character(context, c);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_REFERENCE_ENTITY;
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_REFERENCE_ENTITY:
            HOXML_LOG_STATE("HOXML_STATE_REFERENCE_ENTITY")
            if (c.codepoint == ';')
                hoxml_end_reference(context, HOXML_REF_TYPE_ENTITY);

            else if (HOXML_IS_ASCII_CHAR(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_REFERENCE_NUMERIC:
            HOXML_LOG_STATE("HOXML_STATE_REFERENCE_NUMERIC")
            if (c.codepoint == 'x')
                context->state = HOXML_STATE_REFERENCE_HEX;
            else if (c.codepoint == ';')
                hoxml_end_reference(context, HOXML_REF_TYPE_NUMERIC);
            else if (HOXML_IS_NUMERIC(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_REFERENCE_HEX:
            HOXML_LOG_STATE("HOXML_STATE_REFERENCE_HEX")
            if (c.codepoint == ';')
                hoxml_end_reference(context, HOXML_REF_TYPE_HEX);
            else if (HOXML_IS_HEX_CHAR(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_PROCESSING_INSTRUCTION_BEGIN:
            HOXML_LOG_STATE("HOXML_STATE_PROCESSING_INSTRUCTION_BEGIN")
            if (HOXML_IS_NAME_START_CHAR(c.codepoint)) {
                hoxml_append_character(context, c);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_PROCESSING_INSTRUCTION_TARGET1;
                    context->tag = &(HOXML_STACK->tag);
                }
            } else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_PROCESSING_INSTRUCTION_TARGET1:
            HOXML_LOG_STATE("HOXML_STATE_PROCESSING_INSTRUCTION_TARGET1")
            if (HOXML_IS_WHITESPACE(c.codepoint)) {
                if (hoxml_strcmp(&(HOXML_STACK->tag), context->encoding, "xml", HOXML_ENC_UNKNOWN,
                        HOXML_CASE_INSENSITIVE) && HOXML_STACK->parent != NULL) {

                    context->state = HOXML_STATE_ERROR_INVALID_DOCUMENT_DECLARATION;
                    return HOXML_ERROR_INVALID_DOCUMENT_DECLARATION;
                }
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE) {
                    context->state = HOXML_STATE_PROCESSING_INSTRUCTION_CONTENT;
                    return HOXML_PROCESSING_INSTRUCTION_BEGIN;
                }
            } else if (c.codepoint == '?') {
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_PROCESSING_INSTRUCTION_END;
            } else if (HOXML_IS_NAME_CHAR(c.codepoint))
                hoxml_append_character(context, c);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_PROCESSING_INSTRUCTION_CONTENT:
            HOXML_LOG_STATE("HOXML_STATE_PROCESSING_INSTRUCTION_CONTENT")
            if (c.codepoint == '?') {
                const char* declaration;

                if ((declaration = hoxml_strstr(context->content, context->encoding, "encoding=", HOXML_ENC_UNKNOWN,
                        HOXML_CASE_SENSITIVE)) != NULL) {
                    const char* encoding;

                    if ((encoding = hoxml_strstr(declaration, context->encoding, "\"", HOXML_ENC_UNKNOWN,
                            HOXML_CASE_SENSITIVE)) != NULL || (encoding = hoxml_strstr(declaration, context->encoding,
                            "'", HOXML_ENC_UNKNOWN, HOXML_CASE_SENSITIVE)) != NULL) {
                        switch (context->encoding) {
                        case HOXML_ENC_UNKNOWN:
                            if (hoxml_strcmp(encoding, context->encoding, "\"UTF-8\"", HOXML_ENC_UNKNOWN,
                                    HOXML_CASE_INSENSITIVE) != 0 || hoxml_strcmp(encoding, context->encoding,
                                    "'UTF-8'", HOXML_ENC_UNKNOWN, HOXML_CASE_INSENSITIVE) != 0) {
                                context->encoding = HOXML_ENC_UTF_8;
                            } else if (hoxml_strcmp(encoding, context->encoding, "\"UTF-16\"", HOXML_ENC_UNKNOWN,
                                    HOXML_CASE_INSENSITIVE) != 0 || hoxml_strcmp(encoding, context->encoding,
                                    "'UTF-16'", HOXML_ENC_UNKNOWN, HOXML_CASE_INSENSITIVE) != 0) {

                                context->state = HOXML_STATE_ERROR_ENCODING;
                                return HOXML_ERROR_ENCODING;
                            } break;
                        case HOXML_ENC_UTF_8:
                            if (hoxml_strcmp(encoding, context->encoding, "\"UTF-8\"", HOXML_ENC_UNKNOWN,
                                    HOXML_CASE_INSENSITIVE) == 0 && hoxml_strcmp(encoding, context->encoding,
                                    "'UTF-8'", HOXML_ENC_UNKNOWN, HOXML_CASE_INSENSITIVE) == 0) {

                                context->state = HOXML_STATE_ERROR_ENCODING;
                                return HOXML_ERROR_ENCODING;
                            } break;
                        case HOXML_ENC_UTF_16_LE:
                        case HOXML_ENC_UTF_16_BE:
                            if (hoxml_strcmp(encoding, context->encoding, "\"UTF-16\"", HOXML_ENC_UNKNOWN,
                                    HOXML_CASE_INSENSITIVE) == 0 && hoxml_strcmp(encoding, context->encoding,
                                    "'UTF-16'", HOXML_ENC_UNKNOWN, HOXML_CASE_INSENSITIVE) == 0)
                                return HOXML_ERROR_ENCODING;
                            break;
                        }
                    }
                }
                hoxml_append_terminator(context);
                if (context->state >= HOXML_STATE_NONE)
                    context->state = HOXML_STATE_PROCESSING_INSTRUCTION_END;
            } else {
                if (context->content == NULL)
                    context->content = HOXML_STACK->end + 1;
                hoxml_append_character(context, c);
            } break;
        case HOXML_STATE_DTD_BEGIN1:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN1")
            hoxml_pop_stack(context);
            if (c.codepoint == 'O')
                context->state = HOXML_STATE_DTD_BEGIN2;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN2:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN2")
            if (c.codepoint == 'C')
                context->state = HOXML_STATE_DTD_BEGIN3;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN3:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN3")
            if (c.codepoint == 'T')
                context->state = HOXML_STATE_DTD_BEGIN4;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN4:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN4")
            if (c.codepoint == 'Y')
                context->state = HOXML_STATE_DTD_BEGIN5;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN5:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN5")
            if (c.codepoint == 'P')
                context->state = HOXML_STATE_DTD_BEGIN6;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN6:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN6")
            if (c.codepoint == 'E')
                context->state = HOXML_STATE_DTD_BEGIN7;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN7:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN7")
            if (HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_DTD_BEGIN8;
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_BEGIN8:
            HOXML_LOG_STATE("HOXML_STATE_DTD_BEGIN8")
            if (HOXML_IS_NAME_START_CHAR(c.codepoint))
                context->state = HOXML_STATE_DTD_NAME;
            else if (!HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_NAME:
            HOXML_LOG_STATE("HOXML_STATE_DTD_NAME")
            if (HOXML_IS_WHITESPACE(c.codepoint))
                context->state = HOXML_STATE_DTD_CONTENT;
            else if (!HOXML_IS_NAME_CHAR(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_CONTENT:
            HOXML_LOG_STATE("HOXML_STATE_DTD_CONTENT")

            if (c.codepoint == '[')
                context->state = HOXML_STATE_DTD_OPEN_BRACKET;
            else if (c.codepoint == '>')
                context->state = HOXML_STATE_NONE;
            else if (!HOXML_IS_CHAR_DATA(c.codepoint))
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        case HOXML_STATE_DTD_OPEN_BRACKET:
            HOXML_LOG_STATE("HOXML_STATE_DTD_OPEN_BRACKET")

            if (c.codepoint == ']')
                context->state = HOXML_STATE_DTD_CONTENT;
            break;
        case HOXML_STATE_PROCESSING_INSTRUCTION_END:
            HOXML_LOG_STATE("HOXML_STATE_PROCESSING_INSTRUCTION_END")
            if (c.codepoint == '>')
                return hoxml_end_tag(context);
            else
                context->state = HOXML_STATE_ERROR_SYNTAX;
            break;
        }
    }

    if (context->state == HOXML_STATE_ERROR_INSUFFICIENT_MEMORY) {

        context->iterator = previous_iterator;
        context->stream_length = previous_stream_length;
        context->column--;
        return HOXML_ERROR_INSUFFICIENT_MEMORY;
    }

    return HOXML_ERROR_SYNTAX;
}

void hoxml_push_stack(hoxml_context_t* context) {
    hoxml_node_t* node;

    if ((context->stack == NULL && sizeof(hoxml_node_t) >= context->buffer_length) || (context->stack != NULL &&
            HOXML_STACK->end + 1 + sizeof(hoxml_node_t) >= context->buffer + context->buffer_length)) {
        context->error_return_state = context->state;
        context->state = HOXML_STATE_ERROR_INSUFFICIENT_MEMORY;
        return;
    }

    if (context->stack == NULL)
        node = (hoxml_node_t*)context->buffer;
    else
        node = (hoxml_node_t*)(HOXML_STACK->end + 1);
    if (node != NULL) {

        node->parent = HOXML_STACK;
        node->end = &(node->tag) - 1;
    }
    context->stack = (char*)node;
}

void hoxml_pop_stack(hoxml_context_t* context) {
    hoxml_node_t* popped_node;

    if (context->stack == NULL)
        return;

    popped_node = HOXML_STACK;
    context->stack = (char*)popped_node->parent;

    context->tag = context->attribute = context->value = context->content = NULL;
    memset(popped_node, 0, popped_node->end - (char*)popped_node + 1);
}

void hoxml_append_character(hoxml_context_t* context, hoxml_character_t c) {
    HOXML_STACK->flags &= ~HOXML_FLAG_TERMINATED;

    if (HOXML_STACK->end + c.bytes >= context->buffer + context->buffer_length) {
        context->error_return_state = context->state;
        context->state = HOXML_STATE_ERROR_INSUFFICIENT_MEMORY;
        return;
    }

    memcpy(HOXML_STACK->end + 1, &(c.encoded), c.bytes);
    HOXML_STACK->end += c.bytes;
}

void hoxml_append_terminator(hoxml_context_t* context) {
    size_t bytes;

    if (HOXML_STACK->flags & HOXML_FLAG_TERMINATED)
        return;
    HOXML_STACK->flags |= HOXML_FLAG_TERMINATED;

    bytes = context->encoding == HOXML_ENC_UTF_16_LE || context->encoding == HOXML_ENC_UTF_16_BE ? 2 : 1;
    if (HOXML_STACK->end + bytes >= context->buffer + context->buffer_length) {
        context->error_return_state = context->state;
        context->state = HOXML_STATE_ERROR_INSUFFICIENT_MEMORY;
        return;
    }

    memset(HOXML_STACK->end + 1, '\0', bytes);
    HOXML_STACK->end += bytes;
}

void hoxml_end_reference(hoxml_context_t* context, int type) {
    hoxml_character_t c;
    unsigned long value;
    c.codepoint = c.encoded = 0;
    c.bytes = 0;

    switch (type) {
    case HOXML_REF_TYPE_ENTITY:
        if (hoxml_strcmp(context->reference_start, context->encoding, "lt",
                HOXML_ENC_UNKNOWN, HOXML_CASE_SENSITIVE) != 0) {
            c = hoxml_encode_character('<', context->encoding);
        } else if (hoxml_strcmp(context->reference_start, context->encoding, "gt",
                HOXML_ENC_UNKNOWN, HOXML_CASE_SENSITIVE) != 0) {
            c = hoxml_encode_character('>', context->encoding);
        } else if (hoxml_strcmp(context->reference_start, context->encoding, "amp", HOXML_ENC_UNKNOWN,
                HOXML_CASE_SENSITIVE) != 0) {
            c = hoxml_encode_character('&', context->encoding);
        } else if (hoxml_strcmp(context->reference_start, context->encoding, "apos", HOXML_ENC_UNKNOWN,
                HOXML_CASE_SENSITIVE) != 0) {
            c = hoxml_encode_character('\'', context->encoding);
        } else if (hoxml_strcmp(context->reference_start, context->encoding, "quot", HOXML_ENC_UNKNOWN,
                HOXML_CASE_SENSITIVE) != 0) {
            c = hoxml_encode_character('"', context->encoding);
        } else
            context->state = HOXML_STATE_ERROR_SYNTAX;
        break;
    case HOXML_REF_TYPE_NUMERIC:
        value = strtoul(hoxml_to_ascii(context->reference_start, context->encoding), NULL, 10);
        if (value != 0)
            c = hoxml_encode_character(value, context->encoding);
        else
            context->state = HOXML_STATE_ERROR_SYNTAX;
        break;
    case HOXML_REF_TYPE_HEX:
        value = strtoul(hoxml_to_ascii(context->reference_start, context->encoding), NULL, 16);
        if (value != 0)
            c = hoxml_encode_character(value, context->encoding);
        else
            context->state = HOXML_STATE_ERROR_SYNTAX;
        break;
    }

    if (c.bytes == 0)
        return;

    memset(context->reference_start, 0, HOXML_STACK->end - context->reference_start + 1);
    HOXML_STACK->end = context->reference_start - 1;
    context->reference_start = NULL;
    hoxml_append_character(context, c);

    context->state = context->return_state;
    context->return_state = HOXML_STATE_NONE;
}

void hoxml_begin_tag(hoxml_context_t* context) {
    hoxml_push_stack(context);
    if (context->state >= HOXML_STATE_NONE) {
        context->return_state = context->state;
        context->state = HOXML_STATE_TAG_BEGIN;
    }
}

hoxml_code_t hoxml_end_tag(hoxml_context_t* context) {
    hoxml_node_t *node, *parent;

    context->state = HOXML_STATE_OPEN_TAG;
    context->post_state = HOXML_POST_STATE_TAG_END;
    node = HOXML_STACK;
    parent = node->parent;
    if (node->flags & HOXML_FLAG_END_TAG) {
        if (parent == NULL || hoxml_strcmp(&(node->tag), context->encoding, &(parent->tag), context->encoding,
                HOXML_CASE_SENSITIVE) == 0) {
            context->state = HOXML_STATE_ERROR_TAG_MISMATCH;
            return HOXML_ERROR_TAG_MISMATCH;
        } else {
            hoxml_pop_stack(context);
            context->tag = &(parent->tag);

            context->content = context->tag + hoxml_strlen(context->tag, context->encoding);

            context->content +=
                context->encoding == HOXML_ENC_UTF_16_LE || context->encoding == HOXML_ENC_UTF_16_BE ? 2 : 1;

            HOXML_STACK->flags |= HOXML_FLAG_DECREMENT_DEPTH;
            return HOXML_ELEMENT_END;
        }
    } else if (node->flags & HOXML_FLAG_EMPTY_ELEMENT)
        return HOXML_ELEMENT_END;
    else if (node->flags & HOXML_FLAG_PROCESSING_INSTRUCTION)
        return HOXML_PROCESSING_INSTRUCTION_END;

    context->post_state = HOXML_STATE_NONE;

    HOXML_STACK->flags |= HOXML_FLAG_INCREMENT_DEPTH;
    return HOXML_ELEMENT_BEGIN;
}

int hoxml_post_state_cleanup(hoxml_context_t* context) {
    if (context->post_state != HOXML_STATE_NONE) {
        switch (context->post_state) {
        case HOXML_POST_STATE_TAG_END: {
            int was_document_or_document_type_declaration = 0;

            if (HOXML_STACK->flags & HOXML_FLAG_PROCESSING_INSTRUCTION && hoxml_strcmp(&(HOXML_STACK->tag),
                    context->encoding, "xml", HOXML_ENC_UNKNOWN, HOXML_CASE_INSENSITIVE)) {
                context->state = HOXML_STATE_NONE;
                was_document_or_document_type_declaration = 1;
            }
            hoxml_pop_stack(context);
            if (context->stack == NULL && was_document_or_document_type_declaration == 0)
                return 1;
            break;
        } case HOXML_POST_STATE_ATTRIBUTE_END:

            memset(context->attribute, 0, HOXML_STACK->end - (char*)context->attribute + 1);
            HOXML_STACK->end = context->attribute - 1;

            context->attribute = context->value = NULL;
            break;
        }
        context->post_state = HOXML_STATE_NONE;
    }

    return 0;
}

hoxml_character_t hoxml_decode_character(const char* str, size_t str_length, int encoding) {
    hoxml_character_t c;
    c.encoded = c.codepoint = 0;
    c.bytes = 0;

    switch (encoding) {
    case HOXML_ENC_UNKNOWN:
        c.bytes = 1;
        break;
    case HOXML_ENC_UTF_8:

        if (((str[0] >> 7) & 0x01) == 0x00)
            c.bytes = 1;
        else if (((str[0] >> 5) & 0x07) == 0x06)
            c.bytes = 2;
        else if (((str[0] >> 4) & 0x0F) == 0x0E)
            c.bytes = 3;
        else if (((str[0] >> 3) & 0x1F) == 0x1E)
            c.bytes = 4;
        break;
    case HOXML_ENC_UTF_16_BE:

        if (((str[0] >> 2) & 0x3F) == 0x36 && ((str[2] >> 2) & 0x3F) == 0x37)
            c.bytes = 4;
        else
            c.bytes = 2;
        break;
    case HOXML_ENC_UTF_16_LE:

        if (((str[1] >> 2) & 0x3F) == 0x36 && ((str[3] >> 2) & 0x3F) == 0x37)
            c.bytes = 4;
        else
            c.bytes = 2;
        break;
    }

    if (c.bytes > str_length) {

        c.codepoint = UINT32_MAX;
        c.encoded = 0;
        c.bytes = 0;
        return c;
    }

    switch (encoding) {
    case HOXML_ENC_UNKNOWN:
        c.codepoint = (unsigned)(str[0] & 0xFF);
        break;
    case HOXML_ENC_UTF_8:
        if (c.bytes == 1) {

            c.codepoint = (unsigned)(str[0] & 0x7F);
        } else if (c.bytes == 2) {

            c.codepoint = ((unsigned)(str[0] & 0x1F) << 6) | (unsigned)(str[1] & 0x3F);
        } else if (c.bytes == 3) {

            c.codepoint = ((unsigned)(str[0] & 0x0F) << 12) | ((unsigned)(str[1] & 0x3F) << 6) |
                          ((unsigned)(str[2] & 0x3F) << 0);
        } else if (c.bytes == 4) {

            c.codepoint = ((unsigned)(str[0] & 0x07) << 18) | ((unsigned)(str[1] & 0x3F) << 12) |
                          ((unsigned)(str[2] & 0x3F) << 6)  |  (unsigned)(str[3] & 0x3F);
        } break;
    case HOXML_ENC_UTF_16_BE:
        if (c.bytes == 2) {

            c.codepoint = ((unsigned)(str[0] & 0xFF) << 8) | ((unsigned)(str[1] & 0xFF) << 0);
        } else if (c.bytes == 4) {

            c.codepoint = (((unsigned)(str[0] & 0x03) << 18) | ((unsigned)(str[1] & 0xFF) << 10) |
                           ((unsigned)(str[2] & 0x03) << 8)  | ((unsigned)(str[3] & 0xFF) << 0)) + 0x00010000;
        }
        break;
    case HOXML_ENC_UTF_16_LE:
        if (c.bytes == 2)
            c.codepoint = ((unsigned)(str[1] & 0xFF) << 8) | ((unsigned)(str[0] & 0xFF) << 0);
        else if (c.bytes == 4) {
            c.codepoint = (((unsigned)(str[1] & 0x03) << 18) | ((unsigned)(str[0] & 0xFF) << 10) |
                           ((unsigned)(str[3] & 0x03) << 8)  | ((unsigned)(str[2] & 0xFF) << 0)) + 0x00010000;
        }
        break;
    }

    memcpy(&(c.encoded), str, c.bytes);

    return c;
}

hoxml_character_t hoxml_encode_character(unsigned codepoint, int encoding) {
    hoxml_character_t c;
    char* str;
    c.codepoint = codepoint;
    c.encoded = 0;
    c.bytes = 0;

    str = (char*)&(c.encoded);

    switch (encoding) {
    case HOXML_ENC_UNKNOWN:
    case HOXML_ENC_UTF_8:
        if (codepoint <= 0x0000007F) {
            c.encoded = codepoint;
            c.bytes = 1;
        } else if (codepoint >= 0x000080 && codepoint <= 0x000007FF) {

            str[0] = (char)0xC0 | (char)((codepoint & 0x0000007C0) >> 6);
            str[1] = (char)0x80 | (char)((codepoint & 0x0000000FF) >> 0);
            c.bytes = 2;
        } else if ((codepoint >= 0x00000800 && codepoint <= 0x0000D7FF) ||
                (codepoint >= 0x0000E000 && codepoint <= 0x0000FFFF)) {

            str[0] = (char)0xE0 | (char)((codepoint & 0x0000F000) >> 12);
            str[1] = (char)0x80 | (char)((codepoint & 0x00000FC0) >> 6);
            str[2] = (char)0x80 | (char)((codepoint & 0x0000003F) >> 0);
            c.bytes = 3;
        } else if (codepoint >= 0x00010000 && codepoint <= 0x0010FFFF) {

            str[0] = (char)0xF0 | (char)((codepoint & 0x001C0000) >> 18);
            str[1] = (char)0x80 | (char)((codepoint & 0x0003F000) >> 12);
            str[2] = (char)0x80 | (char)((codepoint & 0x00000FC0) >> 6);
            str[3] = (char)0x80 | (char)((codepoint & 0x0000003F) >> 0);
            c.bytes = 4;
        } else
            c.bytes = 0;
        break;
    case HOXML_ENC_UTF_16_BE:
        if (codepoint <= 0x0000D7FF || (codepoint >= 0x0000E000 && codepoint <= 0x0000FFFF)) {
            str[0] = (char)((codepoint & 0x0000FF00) >> 8);
            str[1] = (char) (codepoint & 0x000000FF);
            c.bytes = 2;
        } else if (codepoint >= 0x00010000 && codepoint <= 0x0010FFFF) {

            codepoint -= 0x00010000;
            str[1] = (char)0xD8 | (char)((codepoint & 0x000C0000) >> 18);
            str[0] =              (char)((codepoint & 0x0003FC00) >> 10);
            str[3] = (char)0xDC | (char)((codepoint & 0x00000300) >> 8);
            str[2] =              (char)((codepoint & 0x000000FF) >> 0);
            c.bytes = 4;
        } else
            c.bytes = 0;
        break;
    case HOXML_ENC_UTF_16_LE:

        if (codepoint <= 0x0000D7FF || (codepoint >= 0x0000E000 && codepoint <= 0x0000FFFF)) {
            str[1] = (char)((codepoint & 0x0000FF00) >> 8);
            str[0] = (char)((codepoint & 0x000000FF) >> 0);
            c.bytes = 2;
        } else if (codepoint >= 0x00010000 && codepoint <= 0x0010FFFF) {
            codepoint -= 0x00010000;
            str[2] = (char)0xD8 | (char)((codepoint & 0x000C0000) >> 18);
            str[3] =              (char)((codepoint & 0x0003FC00) >> 10);
            str[0] = (char)0xDC | (char)((codepoint & 0x00000300) >> 8);
            str[1] =              (char)((codepoint & 0x000000FF) >> 0);
            c.bytes = 4;
        } else
            c.bytes = 0;
        break;
    }

    return c;
}

char* hoxml_to_ascii(const char* str, int encoding) {
    size_t ascii_index;
    const char* it;
    hoxml_character_t c;

    static char ascii[16];
    memset(ascii, 0, sizeof(ascii));

    ascii_index = 0;
    it = str;
    c = hoxml_decode_character(it, 65535, encoding);

    while (c.codepoint != '\0' && ascii_index < sizeof(ascii)) {

        ascii[ascii_index++] = c.codepoint;

        it += c.bytes;
        c = hoxml_decode_character(it, 65535, encoding);
    }

    return ascii;
}

size_t hoxml_strlen(const char* str, int encoding) {
    size_t length = 0;
    const char* it = str;
    hoxml_character_t c = hoxml_decode_character(it++, 65535, encoding);

    while (c.codepoint != '\0') {
        length++;
        c = hoxml_decode_character(it++, 65535, encoding);
    }

    return length;
}

int hoxml_strcmp(const char* str1, int encoding1, const char* str2, const int encoding2, int sensitivity) {
    const char* it1 = str1;
    const char* it2 = str2;
    hoxml_character_t c1 = hoxml_decode_character(it1, 65535, encoding1);
    hoxml_character_t c2 = hoxml_decode_character(it2, 65535, encoding2);

    while (c1.codepoint != '\0' && c2.codepoint != '\0') {

        if ((sensitivity == HOXML_CASE_INSENSITIVE && HOXML_TO_LOWER(c1.codepoint) != HOXML_TO_LOWER(c2.codepoint)) ||
                (sensitivity == HOXML_CASE_SENSITIVE && c1.codepoint != c2.codepoint)) {
            return 0;
        }

        it1 += c1.bytes;
        c1 = hoxml_decode_character(it1, 65535, encoding1);
        it2 += c2.bytes;
        c2 = hoxml_decode_character(it2, 65535, encoding2);
    }

    return c2.codepoint == '\0';
}

const char* hoxml_strstr(const char* haystack, int haystack_encoding, const char* needle, int needle_encoding,
        int sensitivity) {
    const char* it_haystack = haystack;
    const char* it_needle = needle;
    hoxml_character_t c_haystack = hoxml_decode_character(it_haystack, 65535, haystack_encoding);
    hoxml_character_t c_needle = hoxml_decode_character(it_needle, 65535, needle_encoding);

    while (c_haystack.codepoint != '\0') {

        if (c_haystack.codepoint == c_needle.codepoint &&
                hoxml_strcmp(it_haystack, haystack_encoding, it_needle, needle_encoding, sensitivity) != 0) {

            return it_haystack;
        }

        it_haystack += c_haystack.bytes;
        c_haystack = hoxml_decode_character(it_haystack, 65535, haystack_encoding);
    }

    return NULL;
}

#endif

#endif
