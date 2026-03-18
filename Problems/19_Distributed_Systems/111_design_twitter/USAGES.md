# Real-World Applications - Design Twitter

## Social Media Platforms

### Twitter/X Timeline
The actual Twitter uses similar concepts but at massive scale with fanout-on-write vs fanout-on-read trade-offs.

### Facebook News Feed
Aggregates posts from friends, pages, groups using similar merge patterns.

### Instagram Feed
Combines posts from followed accounts with algorithmic ranking.

---

## Content Aggregation

### RSS Readers
Feedly, NewsBlur merge feeds from multiple sources, showing most recent items.

### News Aggregators
Google News, Apple News merge stories from multiple publishers.

---

## Messaging Systems

### Slack/Teams Channels
All Channels view merges messages from multiple channels by time.

### Email Threading
Gmail's conversation view merges related emails chronologically.

---

## Activity Feeds

### GitHub Activity
Dashboard shows recent activity from followed repos and users.

### LinkedIn Feed
Combines posts, job updates, connection activities.

---

## Notification Systems

### Mobile Push Notifications
Notification center merges alerts from multiple apps.

### Monitoring Dashboards
Datadog, Grafana merge events from multiple services.

---

## Event Streaming

### Kafka Consumer Groups
Multiple partitions merged into consumer's view.

### CDC (Change Data Capture)
Debezium merges changes from multiple database tables.

---

## Security Systems

### Security Event Feed
SOC dashboards merge alerts from multiple detection engines.

### Threat Intelligence
Combine indicators from multiple feeds, show most recent.

---

## Key Design Decisions at Scale

1. **Fan-out on write**: Pre-compute feeds when tweet posted
2. **Fan-out on read**: Compute feed when requested
3. **Hybrid**: Cache celebrity tweets, compute for regular users

Small scale (this problem): Fan-out on read is fine.

---

## Why This Matters

The merge-K-sorted-streams pattern is fundamental for:
- Real-time aggregation
- Distributed log merging
- Multi-source data fusion
- Any "what's new from my subscriptions" feature
