<?php
    class Articles {
        public $rss_url;
        public $local_rss_filename;

        public function __construct() {
            $this->rss_url = "https://www.wired.com/feed/category/security/latest/rss";
            $this->local_rss_filename = "wired.xml";
        }

        public function download_rss_file() {
            file_put_contents($this->local_rss_filename, fopen($this->rss_url, 'r'));
        }

        public function print_articles() {
            if(file_exists($this->local_rss_filename)) {
                $rss_feed = simplexml_load_file($this->local_rss_filename);
                $counter = 1;
                foreach($rss_feed->channel->item as $article) {
                    if($counter <= 10) {
                        echo "Index: ". $counter, PHP_EOL;
                        echo "";
                        echo "Title: ". $article->title, PHP_EOL;
                        echo "";
                        echo "Description: ". $article->description , PHP_EOL;
                        echo "";
                        echo "Link: ". $article->link, PHP_EOL;
                        echo "", PHP_EOL;
                    }
                    $counter++;
                }
            }
        }
    }

    $articles = new Articles();
    $articles->download_rss_file();
    $articles->print_articles();