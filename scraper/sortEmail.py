import csv
from collections import defaultdict

# Read the CSV file
emails_by_firm = defaultdict(list)

# Assuming the CSV data is in a file named 'collectedAttorneys - Sheet1.csv'
with open('collectedAttorneys - Sheet1(5).csv', 'r', encoding='utf-8') as file:
    reader = csv.DictReader(file)
    for row in reader:
        firm = row['Firm'].strip()
        email = row['Email'].strip()
        if email:  # Only add non-empty emails
            emails_by_firm[firm].append(email)

# Format output as "company name: email@email.com,email@email.com"
result = []
for firm, emails in emails_by_firm.items():
    if emails:  # Only include firms with emails
        formatted_emails = ','.join(emails)
        result.append(f"{firm}: {formatted_emails}")

# Print the result
for line in result:
    print(line)

# Save to a file
with open('formatted_emails.txt', 'w', encoding='utf-8') as output_file:
    for line in result:
        output_file.write(line + '\n')