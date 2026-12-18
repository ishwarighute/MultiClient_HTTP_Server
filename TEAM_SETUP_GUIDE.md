# Automated C Code Review - Team Setup Guide

## 1. Clone the Repository

Clone the project from GitHub:

    git clone https://github.com/ishwarighute/MultiClient_HTTP_Server.git

Open the project folder in VS Code.

## 2. Install Cppcheck

Download and install Cppcheck on your computer.

Verify the installation:

    cppcheck --version

## 3. Configure the Git Hook

Open the project terminal and run:

    git config core.hooksPath .githooks

This enables the automatic pre-push code review.

## 4. Run the Code Review

To run the high-severity detection script:

    bash scripts/high_severity_check.sh

To run the automated review before pushing:

    git push origin main

The pre-push hook automatically runs Cppcheck.

## 5. Pull Request Review

1. Create a new branch for your changes.
2. Make the required code changes.
3. Test your code.
4. Push your branch to GitHub.
5. Create a Pull Request.
6. Complete the Pull Request template.
7. Review and resolve reported issues.

## 6. Important Notes

- Every team member must install Cppcheck.
- Every team member must configure the Git hook.
- Fix reported errors before pushing.
- Review code before merging a Pull Request.