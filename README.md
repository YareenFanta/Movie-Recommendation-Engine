# Movie Recommendation Engine

A C++ recommendation system supporting **Content-Based Filtering** and **Collaborative Filtering** using cosine similarity over multi-dimensional movie feature vectors.

## Overview

The engine models movies as feature vectors (each feature rated on a `1`–`10` scale) and generates personalized movie recommendations for users based on their watch and rating history:

- **Content-Based Filtering (`recommend_by_content`):** Normalizes a user's ratings by subtracting their mean rating, constructs a weighted feature preference vector, and selects the unseen movie with the highest cosine similarity.
- **Collaborative Filtering (`recommend_by_cf` / `predict_movie_score`):** Identifies the `k` most similar watched movies to each candidate movie via a min-heap (`std::priority_queue`) and predicts the user's rating using a similarity-weighted average.

## Architecture

| Component | Files | Responsibility |
| :--- | :--- | :--- |
| **Movie** | `Movie.h`, `Movie.cpp` | Stores title and release year, implements ordering (`operator<`), stream formatting, and custom hash/equality functions for `std::unordered_map`. |
| **RecommendationSystem** | `RecommendationSystem.h`, `RecommendationSystem.cpp` | Manages the movie catalog and feature vectors, computes cosine similarity, and executes content-based and collaborative filtering algorithms. |
| **User** | `User.h`, `User.cpp` | Stores a user's name, personal rating map (`rank_map`), and reference to a `RecommendationSystem`. |
| **Loaders** | `RecommendationSystemLoader.*`, `UsersLoader.*` | Parses movie feature datasets and user rating matrices (`NA` for unrated entries) from text files. |

## Input File Formats

### Movies File (`Name-Year f1 f2 ... fn`)
```text
TheMagnificentAmbersons-2001 8 6 9 1 1
BrokebackMountain-1966 5 3 7 4 7
Muriel-1980 7 6 8 8 10# Movie-Recommendation-Engine
