# Simple C++ Web Scraper

This is a simple, single-file web scraper and crawler written in C++. It starts from a given seed URL, scrapes specific information from the page (title, description, headers), finds all the links on that page, and adds them to a queue to be crawled. The scraped data is saved into a `scraped_data.csv` file.

This project uses custom-built data structures (`ArrayList`, `Queue`, `VisitedList`) for educational purposes, demonstrating how these fundamental structures can be implemented and used in a real-world application.

## Features

- **Web Crawling**: Traverses websites using a breadth-first approach with a queue.
- **Data Extraction**:
    - Page Title (`<title>`)
    - Meta Description (`<meta name="description">`)
    - All Headers (`<h1>` through `<h6>`)
- **Link Discovery**: Extracts all `href` attributes from `<a>` tags to find new pages.
- **Duplicate Prevention**: Keeps track of visited URLs to avoid redundant processing and infinite loops.
- **CSV Output**: Saves the scraped data in a clean, comma-separated `scraped_data.csv` file.
- **Polite Crawling**: Includes a 2-second delay between requests to avoid overwhelming the server.
- **Custom Data Structures**: Implements basic versions of an `ArrayList` and a `Queue` from scratch.

## Dependencies

To build and run this project, you will need:

- A C++ compiler that supports C++11 or later (e.g., g++).
- The **libcurl** library for making HTTP requests.

## How to Build and Run

1.  **Install Dependencies:**

    *   **On Debian/Ubuntu:**
        ```bash
        sudo apt-get update
        sudo apt-get install libcurl4-openssl-dev
        ```
    *   **On Fedora/CentOS:**
        ```bash
        sudo dnf install libcurl-devel
        ```
    *   **On macOS (using Homebrew):**
        ```bash
        brew install curl
        ```

2.  **Compile the Code:**

    Navigate to the project directory and run the following command to compile `scraper.cpp`.

    ```bash
    g++ scraper.cpp -o scraper -lcurl -std=c++11
    ```

3.  **Run the Scraper:**

    Execute the compiled program:

    ```bash
    ./scraper
    ```

    The scraper will start with the hardcoded URL (`https://example.com`) and begin creating/appending to `scraped_data.csv` in the same directory.

## Code Structure

- **`ArrayList`, `Queue`, `VisitedList`**: Custom data structures to manage URLs and visited links.
- **`WriteCallback`**: A necessary function for `libcurl` to handle the incoming HTTP response data.
- **`PageData` struct**: A simple structure to hold the scraped data for a single page.
- **Extractor Functions (`extractTitle`, `extractMetaDescription`, etc.)**: These functions use C++ regular expressions (`<regex>`) to parse the HTML content and extract the required information.
- **`saveToCSV`**: Appends a `PageData` object as a new row to the `scraped_data.csv` file.
- **`resolveURL`**: Converts relative URLs (e.g., `/about`, `page.html`) found on a page into absolute URLs that can be requested.
- **`crawlWebsite`**: The core function that orchestrates the crawling logic. It manages the URL queue, makes HTTP requests, calls the extractor functions, and saves the data.
- **`main`**: The entry point of the program. It sets the initial URL and starts the crawl.

## Customization

### Changing the Starting URL

To change the website you want to crawl, simply modify the `startUrl` variable in the `main` function in `scraper.cpp`:

```cpp
int main() {
    string startUrl = "https://your-desired-website.com"; // <-- Change this URL
    crawlWebsite(startUrl);
    return 0;
}
```