import streamlit as st
import pandas as pd
import os
from wordcloud import WordCloud
import matplotlib.pyplot as plt

# Load comparisons from CSV (assumes script outputs to CSV)
df = pd.read_csv("video_comparisons.csv")

st.title("Video Analysis Comparison Dashboard")

# Filters
username = st.selectbox("Select Creator", df["username"].unique())
video_id = st.selectbox("Select Video", df[df["username"] == username]["video_id"].unique())
field = st.selectbox("Select Field", df[df["video_id"] == video_id]["field"].unique())

# Display table
st.subheader(f"{field} Comparison")
st.table(df[(df["username"] == username) & (df["video_id"] == video_id) & (df["field"] == field)][["model", "value"]])

# Word cloud for list fields
if field.endswith("winning_elements") or field.endswith("shareability_factors"):
    st.subheader("Word Cloud")
    for _, row in df[(df["username"] == username) & (df["video_id"] == video_id) & (df["field"] == field)].iterrows():
        wc = WordCloud(width=800, height=400).generate(row["value"])
        plt.figure(figsize=(10, 5))
        plt.imshow(wc, interpolation='bilinear')
        plt.axis('off')
        plt.title(f"{row['model']} Word Cloud")
        st.pyplot(plt)
        plt.close()
