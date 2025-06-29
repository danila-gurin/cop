from bridges.bridges import *
from bridges.color import *
from bridges.data_src_dependent import data_source
import sys
import os
import random
import matplotlib.pyplot as plt
import numpy as np
    
    
def makeBarChart(my_list):
    """
    Creates a horizontal bar chart showing the number comments for each post
    """
    # Define magnitude ranges
    ranges = ["0-20", "20-40", "40-60", "60-80", "80-100", 
              "100-120", "120-140", "140-160", "160-180"]
    
    # Initialize a list to count earthquakes in each range
    counts = [0] * len(ranges)
    
    # Count earthquakes in each range
    for post in my_list:
        comment = post.comment_count
        if 0 <= comment < 20:
            counts[0] += 1
        elif 20 <= comment < 40:
            counts[1] += 1
        elif 40 <= comment < 60:
            counts[2] += 1
        elif 60 <= comment < 80:
            counts[3] += 1
        elif 80 <= comment < 100:
            counts[4] += 1
        elif 100 <= comment < 120:
            counts[5] += 1
        elif 120 <= comment < 140:
            counts[6] += 1
        elif 140 <= comment < 160:
            counts[7] += 1
        elif 160 <= comment <= 180:
            counts[8] += 1
    
    # Create the horizontal bar chart
    plt.barh(ranges, counts, color='skyblue')
    plt.xlabel("Number of Comments")
    plt.title("Comments # Across Reddit Posts in r/askscience")
    plt.gca().invert_yaxis()  # Invert y-axis to have the highest range on top
    plt.show()
    



def main():

    # create the Bridges object, set credentials
    bridges = Bridges(0, "dgurin", "607387249817")

    # get reddit data
    my_list = data_source.reddit_data("askscience")[:20]
    
    makeBarChart(my_list)
    
        
    total_count = len(my_list)
    avgScore = sum(post.score for post in my_list) / total_count if total_count > 0 else 0
    highestScore = max(my_list, key=lambda post: post.score) if my_list else None
    lowestScore = min(my_list, key=lambda post: post.score) if my_list else None
    avgCommentCount = sum(post.comment_count for post in my_list) / total_count if total_count > 0 else 0
    mostComments = max(my_list, key=lambda post: post.comment_count) if my_list else None
    leastComments = min(my_list, key=lambda post: post.comment_count) if my_list else None
    print("Average Score: " + str(avgScore))
    print("Highest Score: " + str(highestScore.score))
    print("Lowest Score: " + str(lowestScore.score))
    print("Average Comment Count: " + str(avgCommentCount))
    print("Most Comments: " + str(mostComments.comment_count))
    print("Least Comments: " + str(leastComments.comment_count))
    print("========================================")

    
    highest_votes = []
    medium_votes = []
    lowest_votes = []
    
    for post in my_list:
        if post.vote_ratio > 0.8:
            highest_votes.append(post)
        elif post.vote_ratio >= 0.5:
            medium_votes.append(post)
        else:
            lowest_votes.append(post)
        
        
    print("High # of posts: " + str(len(highest_votes)))
    print("Medium # of posts: " + str(len(medium_votes)))
    print("Low # of posts: " + str(len(lowest_votes)))
    
    posts_with_ten_or_more_comments = [post for post in my_list if post.comment_count >= 10]
    print("All posts with at least 10 comments: ")
    for i in range(0, len(posts_with_ten_or_more_comments)):
        print(f"Title: {posts_with_ten_or_more_comments[i].title}")
        print(f"Author: {posts_with_ten_or_more_comments[i].author}")
        print(f"Score: {posts_with_ten_or_more_comments[i].score}")
        print(f"Vote Ratio: {posts_with_ten_or_more_comments[i].vote_ratio}")
        print(f"Comment Count: {posts_with_ten_or_more_comments[i].comment_count}")
        print(f"Subreddit: {posts_with_ten_or_more_comments[i].subreddit}")
        print(f"PostTime: {posts_with_ten_or_more_comments[i].post_time}")
        print(f"URL: {posts_with_ten_or_more_comments[i].url}")
        print(f"Text: {posts_with_ten_or_more_comments[i].text}")
        print("")   
        print("========================================")
  

    for post in my_list:
        if (my_list[i].author == "snakkerdudaniel"):
            print("Showing posts only made by snakkerdudaniel: ")
            print(f"Title: {my_list[i].title}")
            print(f"Author: {my_list[i].author}")
            print(f"Score: {my_list[i].score}")
            print(f"Vote Ratio: {my_list[i].vote_ratio}")
            print(f"Comment Count: {my_list[i].comment_count}")
            print(f"Subreddit: {my_list[i].subreddit}")
            print(f"PostTime: {my_list[i].post_time}")
            print(f"URL: {my_list[i].url}")
            print(f"Text: {my_list[i].text}")
            print("")
            print("========================================")

            
    earliestPost = min(my_list, key=lambda post: post.post_time) if my_list else None
    latestPost = max(my_list, key=lambda post: post.post_time) if my_list else None
    
    print("Earliest Post:") 
    print(f"Title: {earliestPost.title}")
    print(f"Author: {earliestPost.author}")
    print(f"Score: {earliestPost.score}")
    print(f"Vote Ratio: {earliestPost.vote_ratio}")
    print(f"Comment Count: {earliestPost.comment_count}")
    print(f"Subreddit: {earliestPost.subreddit}")
    print(f"PostTime: {earliestPost.post_time}")
    print(f"URL: {earliestPost.url}")
    print(f"Text: {earliestPost.text}")
    print("")
    print("========================================")

    
    print("Latest Post:")
    print(f"Title: {latestPost.title}")
    print(f"Author: {latestPost.author}")
    print(f"Score: {latestPost.score}")
    print(f"Vote Ratio: {latestPost.vote_ratio}")
    print(f"Comment Count: {latestPost.comment_count}")
    print(f"Subreddit: {latestPost.subreddit}")
    print(f"PostTime: {latestPost.post_time}")
    print(f"URL: {latestPost.url}")
    print(f"Text: {latestPost.text}")
    print("")
    print("========================================")

    
    top_ten_posts = sorted(my_list, key=lambda post: post.comment_count, reverse=True)[:10]
    print("Top 10 Posts by Comment Count:")
    print("========================================")
    for i in range(0, len(top_ten_posts)):
        print(f"Title: {top_ten_posts[i].title}")
        print(f"Author: {top_ten_posts[i].author}")
        print(f"Score: {top_ten_posts[i].score}")
        print(f"Vote Ratio: {top_ten_posts[i].vote_ratio}")
        print(f"Comment Count: {top_ten_posts[i].comment_count}")
        print(f"Subreddit: {top_ten_posts[i].subreddit}")
        print(f"PostTime: {top_ten_posts[i].post_time}")
        print(f"URL: {top_ten_posts[i].url}")
        print(f"Text: {top_ten_posts[i].text}")
        print("")
    




if __name__ == "__main__":
    main()