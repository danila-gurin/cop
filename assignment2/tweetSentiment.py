from atproto import Client
import re

# Bluesky credentials
BLUESKY_HANDLE = "dgurin.bsky.social"  
BLUESKY_APP_PASSWORD = "tmak-ebwk-d3ti-lekz" 

# Lists of positive and negative words
positive_words = [
    "happy", "good", "love", "great", "awesome", "wonderful", "fantastic", "joyful", "excited", 
    "amazing", "excellent", "positive", "successful", "bright", "cheerful", "hopeful", "optimistic", 
    "content", "peaceful", "grateful", "thrilled", "delighted", "satisfied", "blissful", "ecstatic", 
    "enthusiastic", "friendly", "kind", "supportive", "encouraging", "uplifting", "motivated", 
    "energetic", "proud", "confident", "strong", "beautiful", "charming", "fun", "laugh", "smile", 
    "celebrate", "win", "achievement", "progress", "reward", "success", "harmony", "loveable", 
    "admirable", "respectful", "trustworthy"
]

negative_words = [
    "angry", "sad", "hate", "bad", "terrible", "awful", "disappointed", "frustrated", "depressed", 
    "miserable", "annoyed", "upset", "worried", "lonely", "unhappy", "hurt", "jealous", "guilty", 
    "fearful", "pessimistic", "resentful", "hostile", "irritated", "bitter", "regretful", "ashamed", 
    "discouraged", "distressed", "panicked", "overwhelmed", "exhausted", "confused", "neglected", 
    "rejected", "insecure", "humiliated", "offended", "troubled", "vulnerable", "inferior", "worthless", 
    "apathetic", "embarrassed", "critical", "skeptical", "doubtful", "fear", "grief", "pain", "sorrow", 
    "loss", "failure"
]


# Analyze the sentiment of a Bluesky post. Returns 'Positive', 'Negative', or 'Neutral'.
def analyze_post_sentiment(post):
    
    positive_count = sum(1 for word in post.lower().split() if word in positive_words)
    negative_count = sum(1 for word in post.lower().split() if word in negative_words)
    if positive_count > negative_count:
        return "Positive"
    elif negative_count > positive_count:
        return "Negative"
    else:
        return "Neutral"

# Fetch recent posts from Bluesky using the AT Protocol
def fetch_bluesky_posts(query, count=10):
    try:
        # authenicate and create a client instance
        client = Client()
        client.login(BLUESKY_HANDLE, BLUESKY_APP_PASSWORD)
        # search for posts related to the query
        response = client.app.bsky.feed.search_posts({'q': query, 'limit': min(count, 25)})
        # Extract post texts, cleaning URLs and checking if the post has record and text attributes, as well as non-empty text
        post_texts = [re.sub(r'https?://\S+', '', post.record.text.strip()) for post in response.posts if hasattr(post, 'record') and hasattr(post.record, 'text') and post.record.text]
        return post_texts[:count]
    except Exception as e:
        print(f"Error fetching Bluesky posts: {e}")
        return []

def main():
    query = "weather" # Example query to search for posts related to weather
    posts = fetch_bluesky_posts(query, count=10) # fetch 10 posts related to the query specified above
    
    if not posts:
        print("No posts fetched. Check your credentials.")
        posts = []
    
    # print the results
    for i, post in enumerate(posts, 1):
        sentiment = analyze_post_sentiment(post)
        print(f"\nPost {i}: {post}")
        print(f"Sentiment: {sentiment}")


main()
