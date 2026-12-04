const https = require("https");
const fs = require("fs");
const { XMLParser } = require("fast-xml-parser");
const { exit } = require("process");

const rssFeedUrl = "https://www.wired.com/feed/category/security/latest/rss";
const localRssFilename = "wired.xml"

const file = fs.createWriteStream(localRssFilename);


function downloadRss() {
    return new Promise((resolve, reject) => {
        // If wired.xml exists we delete it.
        if (fs.existsSync(localRssFilename)) {
            fs.unlink(localRssFilename, () => {
                console.log("Deleted existing file!")
            });
        }

        // Download a new copy of wired.xml.
        https.get(rssFeedUrl, (response) => {
            response.pipe(file);
            file.on('finish', () => {
                file.close(() => {
                    console.log("Downloaded file!")
                    console.log("");
                    resolve(true);
                });
            });
        });
    });
}

function parseRssFile() {
    const rssFeedContent = fs.readFileSync(localRssFilename, "utf8");
    const parser = new XMLParser();
    const rssFeedJson = parser.parse(rssFeedContent);
    const articles = rssFeedJson.rss.channel.item;

    var counter = 1;
    articles.forEach(article => {
        if (counter <= 10) {
            console.log("Index: " + counter);
            console.log("Title: " + article.title);
            console.log("Description: " + article.description);
            console.log("Link: " + article.link);
            console.log("");
            counter++;
        }
        else {
            exit;
        }
    });
}

(async () => {
    try {
        const downloadedRss = await downloadRss();
        parseRssFile();
    } catch (err) {
        console.error("Something went wrong!");
    }
})();