#include <stdint.h>
#include <string.h>

#include <ti/sysbios/knl/Task.h>
#include <ti/sysbios/knl/Clock.h>

// SlNetSock (sockets “portables” de TI)
#include <ti/net/slnet.h>
#include <ti/net/slnetsock.h>
#include <ti/net/slnetutils.h>

// ================== AJUSTA ESTO ==================
#define DEST_IPV6_STR   "fd00::2"   // IPv6 del nodo destino
#define DEST_UDP_PORT   12345
#define SEND_PERIOD_MS  5000
// =================================================

static void waitForWiSunNetworkUp(void)
{
    // TODO: reemplaza por tu señal real “Wi-SUN joined / IPv6 ready”
    Task_sleep((30000 * 1000) / Clock_tickPeriod);
}

static void sendValueOnce(uint8_t value)
{
    // Si ya inicializas SlNet en otra parte, puedes quitar esto.
    SlNet_init(0);

    int16_t sd = SlNetSock_create(SLNETSOCK_AF_INET6,
                                  SLNETSOCK_SOCK_DGRAM,
                                  SLNETSOCK_PROTO_UDP,
                                  0, 0);
    if (sd < 0) {
        return;
    }

    SlNetSock_AddrIn6_t dst;
    memset(&dst, 0, sizeof(dst));
    dst.sin6_family = SLNETSOCK_AF_INET6;
    dst.sin6_port   = SlNetSock_htons(DEST_UDP_PORT);

    // Convierte "fd00::2" -> binario
    if (SlNetUtil_inetPton(SLNETSOCK_AF_INET6, DEST_IPV6_STR, &dst.sin6_addr) != 1) {
        SlNetSock_close(sd);
        return;
    }

    uint8_t payload[1] = { value };

    (void)SlNetSock_sendTo(sd,
                           payload, sizeof(payload),
                           0,
                           (SlNetSock_Addr_t *)&dst,
                           (SlNetSocklen_t)sizeof(dst));

    SlNetSock_close(sd);
}

void appTaskFxn(uintptr_t arg0, uintptr_t arg1)
{
    (void)arg0; (void)arg1;

    waitForWiSunNetworkUp();

    while (1) {
        sendValueOnce(25);
        Task_sleep((SEND_PERIOD_MS * 1000) / Clock_tickPeriod);
    }
}