#pragma once

#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include "Main/obfuscate.h"
#include "Main/Utils.h"
#include "Main/oxorany.h"
#include "Main/KittyMemory/MemoryPatch.h"

// ---------- Target Libraries ----------
#define ANOGS_LIB oxorany("libanogs.so")
#define UE4_LIB   oxorany("libUE4.so")

// ---------- Types ----------
typedef unsigned long DWORD;
#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t
#define _BOOL8 uint64_t

// ---------- Global Bases ----------
uintptr_t ANOGS = 0;
uintptr_t UE5   = 0;

// ---------- Shellcode Bytes ----------
// MOV X0, #0 ; RET
unsigned char shellcode[] = {0x00, 0x00, 0x80, 0xD2, 0xC0, 0x03, 0x5F, 0xD6};
// RET
unsigned char ret_patch[] = {0xC0, 0x03, 0x5F, 0xD6};

// ==================================================
// MAIN BYPASS
// ==================================================
static void apply_bypass() {

    // ---------- Get Bases ----------
    ANOGS = (uintptr_t)findLibrary(ANOGS_LIB);
    UE5   = (uintptr_t)findLibrary(UE4_LIB);

    if (!ANOGS || !UE5) return;

    // ==================================================
    // libanogs.so — PATCHES
    // ==================================================

    // 0x2191B0 : RET
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x2191B0), "C0 03 5F D6").Modify();

    // 0x3A847C : MOV X0,#0 ; RET
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x3A847C), "00 00 80 D2 C0 03 5F D6").Modify();

    // 0x4DE660 : MOV X0,#0 ; RET
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x4DE660), "00 00 80 D2 C0 03 5F D6").Modify();

    // ==================================================
    // libanogs.so — HOOKED OFFSETS
    // ==================================================
    // Ye dump me "HOOK" mark the. Bypass ke liye RET patch:
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x22EF80), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x239B40), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x306AE0), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x3379F0), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x379EE0), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x3853CC), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x388984), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x3AE4DC), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x3B192C), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x45D840), "C0 03 5F D6").Modify();
    MemoryPatch::createWithHex((uint64_t)(ANOGS + 0x46DD94), "C0 03 5F D6").Modify();

    // ==================================================
    // libUE4.so — PATCH
    // ==================================================

    // 0x82E0530 : MOV X0,#0 ; RET
    MemoryPatch::createWithHex((uint64_t)(UE5 + 0x82E0530), "00 00 80 D2 C0 03 5F D6").Modify();
}

// ==================================================
// THREAD + INIT
// ==================================================
static void *KAMLESHMODZZ_BypassThread(void *) {
    while (!(isLibraryLoaded(ANOGS_LIB) && isLibraryLoaded(UE4_LIB))) {
        sleep(1);
    }
    apply_bypass();
    return nullptr;
}

__attribute__((constructor))
static void KAMLESHMODZZ_BypassInit() {
    pthread_t ptid;
    pthread_create(&ptid, nullptr, KAMLESHMODZZ_BypassThread, nullptr);
    pthread_detach(ptid);
}