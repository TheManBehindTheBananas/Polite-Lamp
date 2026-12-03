from pathlib import Path
Import('env')

grafile = Path(env["PROJECT_DIR"]) / 'src' / 'gratio.txt'
with open(grafile) as gratio:
    env.Append(CPPDEFINES=[('GRATIO', gratio.read().strip())])