#pragma once

#include<stdint.h>
#include<stdio.h>

#ifndef PRESERVE_PRINTF
#define printf(...)	bprintf(INVALID_BUFFER_HANDLE, __VA_ARGS__)
#endif

#define INVALID_BUFFER_HANDLE		((BUFHANDLE)-1)

typedef uint64_t BUFHANDLE;

extern BUFHANDLE ActiveBuffer;

BUFHANDLE CreateBuffer(void);
int DeleteBuffer(BUFHANDLE b);

int SwitchBuffer(BUFHANDLE Buffer);
int CopyBuffer(BUFHANDLE From, BUFHANDLE To);
void ClearScreen(void);
void RefreshScreen(void);

int
#ifdef __GNUC__
__attribute__((format(printf,2,3)))
#endif
bprintf(BUFHANDLE b, const char *format, ...);
int PutsBuffer(BUFHANDLE b, const char *str, size_t StrLen);
void AttachBufferFile(BUFHANDLE Buffer, FILE *Destination, int CloseOnDeletion);

void FlushBuffer(BUFHANDLE Buffer);

