/*_############################################################################
  _## 
  _##  udp_transport_mapping.h  
  _##
  _##  SNMP++ v4.0
  _##  -----------------------------------------------
  _##  Copyright (c) 2001-2026 Jochen Katz, Frank Fock
  _##
  _##  This software is based on SNMP++2.6 from Hewlett Packard:
  _##  
  _##    Copyright (c) 1996
  _##    Hewlett-Packard Company
  _##  
  _##  ATTENTION: USE OF THIS SOFTWARE IS SUBJECT TO THE FOLLOWING TERMS.
  _##  Permission to use, copy, modify, distribute and/or sell this software 
  _##  and/or its documentation is hereby granted without fee. User agrees 
  _##  to display the above copyright notice and this license notice in all 
  _##  copies of the software and any documentation of the software. User 
  _##  agrees to assume all liability for the use of the software; 
  _##  Hewlett-Packard, Frank Fock, and Jochen Katz make no representations 
  _##  about the suitability of this software for any purpose. It is provided 
  _##  "AS-IS" without warranty of any kind, either express or implied. User 
  _##  hereby grants a royalty-free license to any and all derivatives based
  _##  upon this software code base. 
  _##  
  _##########################################################################*/
#ifndef _SNMP_UDP_TRANSPORT_MAPPING_H_
#define _SNMP_UDP_TRANSPORT_MAPPING_H_

#include "snmp_pp/transport_mapping.h"
#include "snmp_pp/uxsnmp.h"

#ifdef SNMP_PP_NAMESPACE
namespace Snmp_pp {
#endif

class DLLOPT UdpTransportMapping : public TransportMapping
{
 public:
  /**
   * Constructor with address.
   */
  UdpTransportMapping(const UdpAddress &addr);

  /**
   * Destructor.
   */
  virtual ~UdpTransportMapping();

  virtual const Address& get_address() const { return listen_address; }

  virtual int send(const Address &address,
                   const unsigned char *message,
                   const unsigned int length);

  virtual int recv(Address &address,
                   unsigned char *message,
                   unsigned int &length,
                   const unsigned int max_length);

  virtual int close();

  virtual Address::addr_type get_addr_type() const { return Address::type_udp; }

  virtual TransportMapping* clone() const { return new UdpTransportMapping(listen_address); }

  SnmpSocket get_socket() const { return fd; }

 protected:
  UdpAddress listen_address;
  SnmpSocket fd;
};

#ifdef SNMP_PP_NAMESPACE
} // end of namespace Snmp_pp
#endif

#endif // _SNMP_UDP_TRANSPORT_MAPPING_H_
