# Rate Limiter - Real-World Applications

## Direct Applications

### 1. API Rate Limiting
Every major API implements rate limiting:
- GitHub API: 5000 requests/hour authenticated
- Twitter API: 15 requests/15 minutes for some endpoints
- Stripe API: 100 requests/second
- AWS API Gateway: Configurable throttling

### 2. DDoS Protection
Network-level rate limiting:
- Cloudflare, AWS Shield, Akamai
- Per-IP request limits
- Geographic-based throttling
- Bot detection and mitigation

### 3. Login Attempt Limiting
Security measure against brute force:
- 5 failed attempts → account lockout
- Progressive delays (1s, 2s, 4s, ...)
- CAPTCHA after N attempts
- IP-based blocking

### 4. Email/SMS Sending
Prevent spam and abuse:
- SendGrid, Twilio rate limits
- Per-sender, per-recipient limits
- Daily/hourly quotas
- Reputation-based throttling

### 5. Database Connection Pools
Resource protection:
- Max connections per user
- Query rate limiting
- Slow query throttling
- Connection timeout management

## Industry Context

### Cloud Providers
- AWS: Request quotas per service
- GCP: Quotas and limits dashboard
- Azure: Throttling policies

### Payment Processing
- Transaction rate limits
- Fraud detection thresholds
- Per-merchant limits
- Geographic velocity checks

### Social Media
- Post/comment rate limits
- Follow/unfollow throttling
- API access tiers (free vs paid)
- Spam prevention

## Interview Relevance

### Why This Problem?
- **Ubiquitous pattern**: Every production system needs it
- **Design discussion**: Many valid approaches
- **Scalability concerns**: Distributed systems follow-up
- **Trade-off analysis**: Accuracy vs memory vs complexity

### Domain-Specific Applications
- Creative Cloud API rate limiting
- Asset upload/download throttling
- Font activation limits
- Stock API request quotas

### Common Follow-ups
1. "How would you implement this in a distributed system?"
2. "What if timestamps can arrive out of order?"
3. "How would you handle different rate limits per user tier?"
4. "What about graceful degradation under load?"

## Implementation Variants

### Redis-Based (Production)
```lua
-- Lua script for atomic sliding window
local key = KEYS[1]
local window = tonumber(ARGV[1])
local limit = tonumber(ARGV[2])
local now = tonumber(ARGV[3])

redis.call('ZREMRANGEBYSCORE', key, 0, now - window)
local count = redis.call('ZCARD', key)

if count < limit then
    redis.call('ZADD', key, now, now)
    redis.call('EXPIRE', key, window / 1000)
    return 1
end
return 0
```

### Token Bucket (Alternative)
```cpp
class TokenBucket {
    double tokens;
    double maxTokens;
    double refillRate;  // tokens per ms
    int64_t lastRefill;
};
```

## Extension Opportunities

### Production Enhancements
1. **Metrics**: Track allow/deny rates per client
2. **Alerting**: Notify when clients hit limits frequently
3. **Adaptive limits**: Adjust based on system load
4. **Fair queuing**: Queue instead of reject
5. **Backpressure**: Slow down instead of reject
