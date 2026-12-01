#!/bin/bash
# Builds statement PDFs (English + Persian) from markdown with pandoc + headless Chromium (Playwright).
set -e
cd "$(dirname "$0")"
meta='<div class="meta">Task: <code>trades</code> · Time limit: 2.5 s · Memory limit: 512 MB</div>'
pandoc index.md -s --mathml --css pdf.css --metadata pagetitle="Best Trades Again" -o en.html
pandoc index-fa.md -s --mathml --css pdf.css --metadata pagetitle="trades" --metadata lang=fa --metadata dir=rtl -o fa.html
sed -i "0,/<\/h1>/s##</h1>${meta}#" en.html fa.html
node print.js en.html statement-en.pdf
node print.js fa.html statement-fa.pdf
rm -f en.html fa.html
echo "built statement-en.pdf statement-fa.pdf"
