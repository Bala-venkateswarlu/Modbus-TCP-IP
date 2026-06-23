/*
 * tcp_echo.c
 *
 *  Created on: 4 May 2026
 *      Author: bala.v
 */

#include "lwip/api.h"
#include "lwip/sys.h"
#include <string.h>
#include "mb_tcp_task.h"

static void tcp_server_thread(void *arg)
{
  struct netconn *conn, *newconn;
  struct netbuf *buf;
  err_t err;
  char *data;
  u16_t len;

  conn = netconn_new(NETCONN_TCP);

  if (conn != NULL)
  {
    netconn_bind(conn, NULL, 502);   // use port 5000
    netconn_listen(conn);

    while (1)
    {
      err = netconn_accept(conn, &newconn);

      if (err == ERR_OK)
      {
        while (netconn_recv(newconn, &buf) == ERR_OK)
        {
          do
          {
            netbuf_data(buf, (void**)&data, &len);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, 0);
            // Check received message
            if (strncmp(data, "hello", 5) == 0)
            {
            	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, 1);
              char reply[] = "yes i am from stm32\r\n";
              netconn_write(newconn, reply, strlen(reply), NETCONN_COPY);
              prvTcpPollTask( NULL );
            }
            else
            {
              char reply[] = "unknown command\r\n";
              netconn_write(newconn, reply, strlen(reply), NETCONN_COPY);
            }

          } while (netbuf_next(buf) >= 0);

          netbuf_delete(buf);
        }

        netconn_close(newconn);
        netconn_delete(newconn);
      }
    }
  }
}

void tcpecho_init(void)
{
  sys_thread_new("tcp_server", tcp_server_thread, NULL, 512, 3);
}
