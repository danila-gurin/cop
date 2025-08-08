
import pandas as pd
import json
import matplotlib.pyplot as plt
import os
from collections import defaultdict
import numpy as np

# Function to flatten nested JSON for comparison, excluding specified fields
def flatten_dict(d, parent_key='', sep='_', exclude_fields=None):
    if exclude_fields is None:
        exclude_fields = []
    items = []
    for k, v in d.items():
        new_key = f"{parent_key}{sep}{k}" if parent_key else k
        if new_key in exclude_fields:
            continue
        if isinstance(v, dict):
            items.extend(flatten_dict(v, new_key, sep, exclude_fields).items())
        elif isinstance(v, list):
            items.append((new_key, ', '.join(map(str, v))))
        else:
            items.append((new_key, v))
    return dict(items)

# Function to load and clean CSV data
def load_and_clean_data(csv_file):
    df = pd.read_csv(csv_file, skipinitialspace=True)
    
    # Clean and parse JSON columns
    for col in ['video_metadata', 'structured_analysis']:
        df[col] = df[col].apply(lambda x: json.loads(x) if pd.notnull(x) else {})
    
    # Remove empty rows
    df = df.dropna(subset=['id', 'user_id', 'platform', 'video_id'])
    
    return df

# Function to validate accounts and video counts
def validate_data(df):
    accounts = df['username'].unique()
    print(f"Identified {len(accounts)} accounts: {accounts}")
    
    for account in accounts:
        account_videos = df[df['username'] == account]['video_id'].unique()
        print(f"Account {account} has {len(account_videos)} videos: {account_videos}")
        
        for video_id in account_videos:
            analyses = df[(df['username'] == account) & (df['video_id'] == video_id)]['model'].unique()
            print(f"Video {video_id} for {account} has {len(analyses)} analyses: {analyses}")

# Function to group videos by likes and compare structured_analysis fields
def compare_analyses(df):
    # Extract likes from video_metadata
    df['likes'] = df['video_metadata'].apply(lambda x: x.get('likes', 0))
    
    # Group by username and likes to identify same videos
    grouped = df.groupby(['username', 'likes'])
    
    # Dictionary to store comparisons
    comparisons = defaultdict(list)
    
    # Fields to exclude from pattern_insights and engagement_pattern
    exclude_fields = [
        'pattern_insights_engagement_rate',
        'pattern_insights_brand_alignment_score',
        'engagement_pattern_engagement_rate',
        'engagement_pattern_brand_alignment_score'
    ]
    
    for (username, likes), group in grouped:
        video_ids = group['video_id'].unique()
        if len(video_ids) != 1:
            print(f"Warning: Multiple video IDs for username {username} and likes {likes}: {video_ids}")
            continue
        
        video_id = video_ids[0]
        print(f"Comparing analyses for video {video_id} by {username} with {likes} likes")
        
        # Get structured_analysis for each model
        for _, row in group.iterrows():
            model = row['model']
            structured_analysis = flatten_dict(row['structured_analysis'], exclude_fields=exclude_fields)
            for field, value in structured_analysis.items():
                comparisons[(username, video_id, field)].append({
                    'model': model,
                    'value': value
                })
    
    return comparisons

# Function to generate bar charts for numeric fields and CSV for all fields
def generate_outputs(comparisons, output_dir="outputs", csv_file="video_comparisons.csv"):
    if not os.path.exists(output_dir):
        os.makedirs(output_dir)
    
    # Prepare CSV data
    csv_data = []
    for (username, video_id, field), data in comparisons.items():
        for d in data:
            csv_data.append({
                "username": username,
                "video_id": video_id,
                "field": field,
                "model": d["model"],
                "value": str(d["value"])  # Convert to string to handle mixed types
            })
    
    # Save to CSV
    comparison_df = pd.DataFrame(csv_data)
    comparison_df.to_csv(csv_file, index=False)
    print(f"Saved comparisons to: {csv_file}")
    
    # Generate bar charts for numeric fields
    for (username, video_id, field), data in comparisons.items():
        models = [d['model'] for d in data]
        values = [d['value'] for d in data]
        
        # Skip if all values are identical (no variation to plot)
        if len(set(values)) <= 1:
            continue
        
        # Handle numeric values
        try:
            values = [float(v) if isinstance(v, (int, float)) or (isinstance(v, str) and v.replace('.', '', 1).isdigit()) else v for v in values]
            if all(isinstance(v, (int, float)) for v in values):
                # Numeric values: use bar chart
                plt.figure(figsize=(8, 6))
                plt.bar(models, values, color=['#4CAF50', '#2196F3', '#FF9800'])
                plt.title(f"{field} for Video {video_id} by {username}")
                plt.xlabel("Model")
                plt.ylabel(field)
                plt.tight_layout()
                
                # Save chart
                safe_field = field.replace('/', '_').replace(' ', '_')
                filename = f"{output_dir}/{username}_{video_id}_{safe_field}.png"
                plt.savefig(filename)
                plt.close()
                print(f"Saved chart: {filename}")
        except Exception as e:
            print(f"Error plotting {field} for video {video_id} by {username}: {e}")

# Main execution
if __name__ == "__main__":
    csv_file = "model comparison - analyses_rows(1).csv"
    
    # Loading and cleaning data
    df = load_and_clean_data(csv_file)
    
    # Validating accounts and video counts
    validate_data(df)
    
    # Comparing analyses
    comparisons = compare_analyses(df)
    
    # Generating charts and CSV
    generate_outputs(comparisons)
