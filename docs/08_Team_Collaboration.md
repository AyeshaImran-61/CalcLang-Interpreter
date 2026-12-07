# 8. Team Collaboration and Project Management

## 8.1 Purpose

The project is intended to be developed collaboratively through a shared GitHub repository. Version control supports change tracking, code review, integration, and accountability.

## 8.2 Repository information

Complete these fields before submission:

- GitHub repository: [https://github.com/AyeshaImran-61/CalcLang-Interpreter]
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




Suggested tasks:

| Task | Suggested status |
|---|---|
| Define CalcLang language rules | [DONE] |
| Design token specification | [DONE] |
| Implement scanner | [DONE] |
| Design and transform grammar | [DONE] |
| Calculate FIRST and FOLLOW | [DONE] |
| Implement parser and evaluator | [DONE] |
| Implement symbol table | [DONE] |
| Add error handling | [DONE] |
| Build browser IDE | [DONE] |
| Execute final test suite | [DONE] |
| Prepare documentation and presentation | [DONE] |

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
