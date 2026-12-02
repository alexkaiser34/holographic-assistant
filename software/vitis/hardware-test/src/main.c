#include "xparameters.h"
#include "xil_io.h"
#include "xil_printf.h"
#include "xil_cache.h"

#define BRAM_BASE XPAR_AXI_BRAM_CTRL_0_BASEADDR
#define BRAM_END  XPAR_AXI_BRAM_CTRL_0_HIGHADDR

static int test_memory(UINTPTR addr, u32 value)
{
    /* Validate address range and alignment */
    if (addr < BRAM_BASE || addr > BRAM_END - 3 ||
        (addr & 0x3))
    {
        xil_printf("[INVALID] Address: 0x%08x\r\n", (u32)addr);
        return -1;
    }

    Xil_Out32(addr, value);
    u32 result = Xil_In32(addr);

    xil_printf("[%s] Addr: 0x%08x Write: 0x%08x Read: 0x%08x\r\n",
               result == value ? "PASS" : "FAIL",
               (u32)addr, value, result);

    return result == value ? 0 : -1;
}

int main(void)
{
    Xil_DCacheDisable();

    xil_printf("\r\n=== KV260 BRAM Test ===\r\n");

    /* Valid addresses */
    test_memory(BRAM_BASE,        0x12345678);
    test_memory(BRAM_BASE + 0x04, 0xDEADBEEF);
    test_memory(BRAM_BASE + 0x08, 0xAAAAAAAA);
    test_memory(BRAM_BASE + 0x10, 0x55555555);
    test_memory(BRAM_BASE + 0x100, 0xFFFFFFFF);
    test_memory(BRAM_BASE + 0x400, 0x00000000);
    test_memory(BRAM_END - 3,     0xCAFEBABE);

    /* Invalid addresses */
    test_memory(BRAM_BASE - 4, 0x12345678);
    test_memory(BRAM_END + 1,  0x12345678);
    test_memory(BRAM_BASE + 1, 0x12345678);

    xil_printf("=== Test Complete ===\r\n");

    return 0;
}