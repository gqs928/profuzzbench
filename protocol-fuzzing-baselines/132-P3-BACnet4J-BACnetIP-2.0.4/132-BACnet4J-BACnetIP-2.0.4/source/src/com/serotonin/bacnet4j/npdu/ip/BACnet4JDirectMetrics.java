package com.serotonin.bacnet4j.npdu.ip;
import java.util.concurrent.atomic.AtomicLong;
public final class BACnet4JDirectMetrics {
  public static final AtomicLong udpReceived=new AtomicLong();
  public static final AtomicLong parserStarted=new AtomicLong();
  public static final AtomicLong parserCompleted=new AtomicLong();
  public static final AtomicLong apdusParsed=new AtomicLong();
  public static final AtomicLong apdusDispatched=new AtomicLong();
  public static final AtomicLong whoIsHandled=new AtomicLong();
  public static final AtomicLong outboundApdusSent=new AtomicLong();
  private BACnet4JDirectMetrics() {}
}
