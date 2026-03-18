# Real-World Applications - Design Hit Counter

## Web Analytics

### Page View Counting
Track page views in the last 5 minutes for real-time dashboards.

### Click-Through Rate
Count clicks on ads or links within a time window for CTR calculation.

---

## Rate Limiting

### API Rate Limits
"100 requests per minute" uses same sliding window concept.

### DDoS Protection
Track request rates to detect and block attack patterns.

---

## Monitoring & Alerting

### Error Rate Tracking
Count errors in rolling window to trigger alerts when threshold exceeded.

### Latency Percentiles
Track request counts in time buckets for latency calculations.

---

## Security Systems

### Event Rate Monitoring
Track security events per host to detect anomalies.

### Login Attempt Tracking
Count failed logins to detect brute force attacks.

### Telemetry Ingestion Rate
Monitor event ingestion rates for pipeline health.

---

## Gaming

### Actions Per Second
Track player actions to detect cheating (impossible click rates).

### Server Load
Count active players or operations per second.

---

## IoT / Sensors

### Sensor Readings
Count readings in time window for averaging or anomaly detection.

### Device Heartbeats
Track heartbeats to detect disconnected devices.

---

## Database Systems

### Query Rate
Track queries per second for capacity planning.

### Connection Counting
Monitor connection attempts for security.

---

## Key Design Considerations

1. **Memory vs Precision**: Fixed array (O(300)) vs queue (O(hits))
2. **Concurrent Access**: Need thread-safe version for production
3. **Distributed Counting**: Requires coordination (Redis, etc.)
4. **Clock Skew**: Real systems need to handle time sync issues

---

## Why This Matters

Sliding window counting is fundamental for:
- Real-time analytics
- Rate limiting
- Anomaly detection
- Resource management

Every monitoring and security system uses variants of this pattern.
