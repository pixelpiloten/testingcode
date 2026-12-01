
use feed_rs::parser;
use std::error::Error;

const FEED_URL: &str =
    "https://www.wired.com/feed/category/security/latest/rss";

fn main() -> Result<(), Box<dyn Error>> {
    // Fetch RSS feed
    let response = reqwest::blocking::get(FEED_URL)?
        .error_for_status()?;

    let content = response.bytes()?;

    // Parse RSS/XML
    let feed = parser::parse(content.as_ref())?;

    // Print every entry
    for (index, entry) in feed.entries.iter().enumerate() {
        if index <= 9 {
            let title = entry.title
                .as_ref()
                .map_or("No title", |t| t.content.as_str());

            let description = entry.summary
                .as_ref()
                .map_or("No description", |s| s.content.as_str());

            let link = entry.links
                .first()
                .map_or("No link", |l| l.href.as_str());

            println!();
            println!("Item: {}", index + 1);
            println!("Title: {}", title);
            println!("Description: {}", description);
            println!("Link: {}", link);
            
        }
        else {
            break;
        }
    }

    Ok(())
}
