#include "initiator.h"
#include "iface.h"
#include "log.h"

struct iscsi_ipc *ipc;

int iface_is_bound_by_hwaddr(struct iface_rec *iface)
{
	(void)iface;
	return 0;
}

int iface_is_bound_by_netdev(struct iface_rec *iface)
{
	(void)iface;
	return 0;
}

int iface_is_bound_by_ipaddr(struct iface_rec *iface)
{
	(void)iface;
	return 0;
}

int net_get_netdev_from_hwaddress(char *hwaddress, char *netdev)
{
	(void)hwaddress;
	(void)netdev;
	return -1;
}

void daemon_init(void)
{
}

int log_level;

void log_warning(const char *fmt, ...)
{
	(void)fmt;
}

void log_error(const char *fmt, ...)
{
	(void)fmt;
}

void log_debug(int level, const char *fmt, ...)
{
	(void)level;
	(void)fmt;
}

void sess_log_connect(int level, struct iscsi_session *session,
		      const char *fmt, ...)
{
	(void)level;
	(void)session;
	(void)fmt;
}
