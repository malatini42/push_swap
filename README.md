# push_swap 📚

Push_swap 2021 - (Common Core).

The aim is to sort data stacks, using the lowest possible number of actions.

- Actual Status : validated.
- Result : 125%

[Watch](https://youtu.be/Q-MtspTmFSs)

To install vizualizer's needed dependency on macOS:

```sh
brew install python-tk
```

To use the visualizer, run `make` in the push_swap folder, than :

```sh
python3 python_visualizer.py `ruby -e "puts (-50..50).to_a.shuffle.join(' ')"`
```

![fullAlgorithm](https://github.com/malatinipro/push_swap/assets/77189438/b606fbf9-5715-470d-a632-4710e7b1b89a)
<img width="1055" alt="visualizer" src="https://github.com/malatinipro/push_swap/assets/77189438/a6bb0965-e178-4ba2-95f9-60a251264115">
<img width="1420" alt="test" src="https://github.com/malatinipro/push_swap/assets/77189438/8cbac07d-896b-4c6e-ba14-19b22f1817d4">
<img width="1407" alt="norminette" src="https://github.com/malatinipro/push_swap/assets/77189438/0fe74deb-ae4f-49b0-906d-74677fedb439">

## Windows

Use [WSL 2 with Ubuntu 24.04](WINDOWS.md) to build and run this POSIX project on Windows.
