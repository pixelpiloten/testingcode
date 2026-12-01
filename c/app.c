
#include <stdio.h>
#include <curl/curl.h>
#include <libxml/parser.h>
#include <libxml/tree.h>

#define RSSFEED_URL "https://www.wired.com/feed/category/security/latest/rss"
#define LOCAL_RSSFEED_FILENAME "wired.xml"

void downloadRSS() {
    CURL *curl;
    CURLcode res;
    FILE *fp;

    // Open output file
    fp = fopen(LOCAL_RSSFEED_FILENAME, "wb");

    // Initialize curl
    curl = curl_easy_init();

    // Configure request
    curl_easy_setopt(curl, CURLOPT_URL, RSSFEED_URL);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    // Perform request
    res = curl_easy_perform(curl);

    // Cleanup
    curl_easy_cleanup(curl);
    fclose(fp);
}

void parseXML() {
    // Load local XML file.
    xmlDoc *doc = xmlReadFile(LOCAL_RSSFEED_FILENAME, NULL, 0);

    // Get root element.
    xmlNode *root = xmlDocGetRootElement(doc);

    int counter = 1;

    // Find channel.
    for (xmlNode *channel = root->children; channel; channel = channel->next) {

        // Iterate through RSS items.
        for (xmlNode *item = channel->children; item; item = item->next) {
            // Skip anything that isn't an item element.
            if (item->type != XML_ELEMENT_NODE ||
                xmlStrcmp(item->name, BAD_CAST "item") != 0) {
                continue;
            }
            // Only print the 10 latest articles.
            if (counter <= 10) {
                xmlChar *title = NULL;
                xmlChar *description = NULL;
                xmlChar *link = NULL;

                // Extract article fields.
                for (xmlNode *field = item->children; field; field = field->next) {
                    if (xmlStrcmp(field->name, BAD_CAST "title") == 0)
                        title = xmlNodeGetContent(field);
                    else if (xmlStrcmp(field->name, BAD_CAST "description") == 0)
                        description = xmlNodeGetContent(field);
                    else if (xmlStrcmp(field->name, BAD_CAST "link") == 0)
                        link = xmlNodeGetContent(field);
                }

                // Print article.
                printf("Item: %d\n", counter);
                printf("Title: %s\n", title ? (char *)title : "");
                printf("Description: %s\n", description ? (char *)description : "");
                printf("Link: %s\n\n", link ? (char *)link : "");

                // Free allocated strings.
                xmlFree(title);
                xmlFree(description);
                xmlFree(link);
            }
            counter++;
        }

    }

    // Cleanup.
    xmlFreeDoc(doc);
    xmlCleanupParser();
}

int main() {
    downloadRSS();
    parseXML();
    return 0;
}
