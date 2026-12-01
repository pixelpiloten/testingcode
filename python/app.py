import requests
import xml.etree.ElementTree as ET

# Global variables.
rssfeed_url = 'https://www.wired.com/feed/category/security/latest/rss'
local_xml_filename = 'wired.xml'

def downloadRSS():
    rssfeed_response = requests.get(rssfeed_url)
    with open(local_xml_filename, 'wb') as local_xml_file:
        local_xml_file.write(rssfeed_response.content)

def main():
    # load rss from web to update existing xml file
    downloadRSS()

    # create element tree object
    xml_tree = ET.parse(local_xml_filename)

    # get root element
    xml_root = xml_tree.getroot()

    counter = 1

    # iterate news items
    for article in xml_root.findall('./channel/item'):
        if counter <= 10:
            title = article.find('title').text
            description = article.find('description').text
            link = article.find('link').text
            print("")
            print("Item: %s" % counter)
            print("Title: %s" % title)
            print("Description: %s" % description)
            print("Link: %s" % link)
            counter += 1
        else:
            break


    
if __name__ == "__main__":
    main()