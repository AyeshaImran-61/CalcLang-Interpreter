# 8. Team Collaboration and Project Management

## 8.1 Purpose

The project is intended to be developed collaboratively through a shared GitHub repository. Version control supports change tracking, code review, integration, and accountability.

## 8.2 Repository information

Complete these fields before submission:

- GitHub repository: [Insert repository URL]
- Team members: [AyeshaImran,AbeerAwais,QandeelAsim]
- Project coordinator: [Mr.Arham]

## 8.3 Suggested work areas

| Work area | Responsibilities | Assigned member |
|---|---|---|
| Language design | Token definitions, language rules, grammar | [Ayesha] |
| Scanner | Token representation, DFA/scanner implementation, lexical tests | [Ayesha] |
| Parser and evaluator | Recursive-descent parser, precedence, symbol table, runtime checks | [Ayesha] |
| Integration and UI | CLI integration, Python server, browser interface, integration tests | [Abeer] |
| Documentation and presentation | Technical report, diagrams, test evidence, slides | [Qandeel] |



## 8.4 Suggested GitHub workflow

1. Clone the shared repository.
2. Create a feature branch for a specific task.
3. Make focused changes.
4. Build and test the changes locally.
5. Commit with a descriptive message.
6. Push the branch.
7. Open a pull request.
8. Review and merge after resolving conflicts.

Example commands:

```bash
git clone <repository-url>
cd CalcLang-Interpreter

git checkout -b feature/scanner-improvements

git add .
git commit -m "Implement scanner token recognition"
git push -u origin feature/scanner-improvements
```

Use the actual repository URL in place of `<repository-url>`.

## 8.5 Suggested commit-message examples

```text
feat: implement lexical scanner
feat: add recursive-descent parser
feat: implement variable symbol table
feat: add browser-based IDE
test: add comprehensive CalcLang test program
docs: document grammar and FIRST FOLLOW sets
fix: improve runtime error reporting
```

These are examples, not evidence of commits that have already occurred.

## 8.6 Kanban board

A simple Kanban board can use these columns:

- Backlog
- To Do
- In Progress
- Review
- Done

Suggested tasks:

| Task | Suggested status |
|---|---|
| Define CalcLang language rules | [Update] |
| Design token specification | [Update] |
| Implement scanner | [Update] |
| Design and transform grammar | [Update] |
| Calculate FIRST and FOLLOW | [Update] |
| Implement parser and evaluator | [Update] |
| Implement symbol table | [Update] |
| Add error handling | [Update] |
| Build browser IDE | [Update] |
| Execute final test suite | [Update] |
| Prepare documentation and presentation | [Update] |

## 8.7 Evidence for teamwork marks

Include genuine evidence such as:

- GitHub contributors page.
- Commit history showing contributions.
- Pull requests and reviews, if used.
- Kanban board screenshot.
- Meeting notes or task allocation.
- A short description of each member's actual contribution.

## 8.8 Reflection

The project provides practical experience in dividing a software system into components, coordinating scanner/parser integration, testing shared interfaces, using version control, and documenting technical decisions. Complete this section with a truthful account of the team's actual collaboration.
