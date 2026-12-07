#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * Simulated peripheral register block.
 */
typedef struct
{
    volatile uint32_t control;
    volatile uint32_t status;
    volatile uint32_t data;
    volatile uint32_t interrupt_enable;

} peripheral_registers_t;

/*
 * Register bit definitions.
 */
#define CONTROL_ENABLE          (UINT32_C(1) << 0U)
#define CONTROL_INTERRUPT_ENABLE (UINT32_C(1) << 1U)

#define STATUS_READY            (UINT32_C(1) << 0U)

/*
 * Enable the peripheral.
 */
static void peripheral_enable(
    volatile peripheral_registers_t *peripheral)
{
    if (peripheral == NULL)
    {
        return;
    }

    peripheral->control |= CONTROL_ENABLE;
}

/*
 * Disable the peripheral.
 */
static void peripheral_disable(
    volatile peripheral_registers_t *peripheral)
{
    if (peripheral == NULL)
    {
        return;
    }

    peripheral->control &= ~CONTROL_ENABLE;
}

/*
 * Enable peripheral interrupts.
 */
static void peripheral_interrupt_enable(
    volatile peripheral_registers_t *peripheral)
{
    if (peripheral == NULL)
    {
        return;
    }

    peripheral->control |= CONTROL_INTERRUPT_ENABLE;
}

/*
 * Check whether the peripheral is ready.
 */
static bool peripheral_is_ready(
    volatile peripheral_registers_t *peripheral)
{
    if (peripheral == NULL)
    {
        return false;
    }

    return (peripheral->status & STATUS_READY) != 0U;
}

/*
 * Write data to the peripheral.
 */
static void peripheral_write_data(
    volatile peripheral_registers_t *peripheral,
    uint32_t data)
{
    if (peripheral == NULL)
    {
        return;
    }

    peripheral->data = data;
}

int main(void)
{
    /*
     * Simulated hardware register block.
     */
    peripheral_registers_t simulated_peripheral = {0};

    volatile peripheral_registers_t *peripheral =
        &simulated_peripheral;

    printf("REUSABLE PERIPHERAL ACCESS FUNCTIONS\n");
    printf("====================================\n");

    /*
     * Enable peripheral.
     */
    peripheral_enable(peripheral);

    printf("\nPERIPHERAL CONTROL\n");
    printf("Control register: 0x%08X\n",
           (unsigned int)peripheral->control);

    /*
     * Enable interrupts.
     */
    peripheral_interrupt_enable(peripheral);

    printf("After enabling interrupts: 0x%08X\n",
           (unsigned int)peripheral->control);

    /*
     * Simulate hardware setting its ready bit.
     */
    simulated_peripheral.status |= STATUS_READY;

    printf("\nPERIPHERAL STATUS\n");

    if (peripheral_is_ready(peripheral))
    {
        printf("Peripheral is READY.\n");
    }
    else
    {
        printf("Peripheral is NOT READY.\n");
    }

    /*
     * Write data.
     */
    peripheral_write_data(peripheral, UINT32_C(0x12345678));

    printf("\nDATA REGISTER\n");
    printf("Written data: 0x%08X\n",
           (unsigned int)peripheral->data);

    /*
     * Disable peripheral.
     */
    peripheral_disable(peripheral);

    printf("\nPERIPHERAL DISABLED\n");
    printf("Control register: 0x%08X\n",
           (unsigned int)peripheral->control);

    /*
     * Demonstrate NULL pointer protection.
     */
    printf("\nNULL POINTER TEST\n");

    peripheral_enable(NULL);

    printf("NULL pointer handled safely.\n");

    return 0;
}
